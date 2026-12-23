/* dump.c -- serialize es' initial state as a binary image */

#include "es.h"
#include "gc.h"
#include "dump.h"
#include "var.h"
#include "term.h"

/*
 * dump.c runs the script initial.es, and then prints binary-encoded C data
 * structures to represent the state of the shell's variables after the script
 * has completed.
 *
 * since these are read-only they cannot point to structures that need to be
 * garbage-collected.  (think of this like a very old generation in a
 * generational collector.)  top-level `let` statements cannot be represented.
 *
 * dump.h describes the format of the encoding.  in order that addresses are
 * internally consistent, garbage collection is disabled during the dumping
 * process.
 */

/*
 * intermediate data structures
 */

static char **strings;	/* array of strings */
static Buffer *buf;	/* buffer containing binary-encoded assignments */

/* various counters. the first three are required for accurate decoding, while
 * the remainder are just used to size the memory space for the decoded data */
static size_t nstrings, ndefs, nbindings;
static size_t ntree1, ntree2, nclosure, nterm, nlist;


/*
 * functions to build the intermediate data structures from C vars
 */

typedef struct StrSet StrSet;
struct StrSet {
	char *str;
	size_t count;
	StrSet *next;
};
StrSet *strset = NULL;

static void addstring(char *str) {
	StrSet *s;
	for (s = strset; s != NULL; s = s->next) {
		if (streq(s->str, str)) {
			s->count++;
			return;
		}
	}
	nstrings++;

	s = strset;
	strset = ealloc(sizeof(StrSet));
	strset->str = str;
	strset->count = 1;
	strset->next = s;
}

typedef struct BindingSet BindingSet;
struct BindingSet {
	Binding *binding;
	BindingSet *next;
};
BindingSet *bindingset = NULL;

/* return one-based binding index, or 0 if not found */
static size_t findbinding(Binding *b) {
	BindingSet *bp;
	size_t i = 0;
	for (bp = bindingset; bp != NULL; bp = bp->next) {
		i++;
		if (bp->binding == b)
			return i;
	}
	return 0;
}

static void addbinding(Binding *b) {
	BindingSet *bp = bindingset;
	nbindings++;
	bindingset = ealloc(sizeof(BindingSet));
	bindingset->binding = b;
	bindingset->next = bp;
}

static void scantree(Tree *t) {
	if (t == NULL)
		return;
	switch (t->kind) {
	case nWord: case nQword: case nPrim:
		addstring(t->u[0].s);
		break;
	case nCall: case nThunk: case nVar:
		scantree(t->u[0].p);
		break;
	default:
		scantree(t->u[0].p);
		scantree(t->u[1].p);
	}
}

static void scanlist(List *list);

static void scanbinding(Binding *b) {
	if (b == NULL || findbinding(b) > 0)
		return;
	addbinding(b);
	addstring(b->name);
	scanbinding(b->next);
	scanlist(b->defn);
}

static void scanlist(List *list) {
	for (; list != NULL; list = list->next) {
		Term *t = list->term;
		if (t->str != NULL) {
			addstring(t->str);
		} else {
			if (t->closure->binding != NULL)
				scanbinding(t->closure->binding);
			scantree(t->closure->tree);
		}
	}
}

static void scandefs(void UNUSED *ignore, char *key, void *value) {
	addstring(key);
	scanlist(((Var *)value)->defn);
}

static void mkauxstructures(void) {
	StrSet *s;
	size_t maxcount = 0, stri = 0;

	/* scandefs builds BindingSet for us */
	dictforall(vars, scandefs, NULL);

	for (s = strset; s != NULL; s = s->next) {
		if (s->count > maxcount)
			maxcount = s->count;
	}
	if (nstrings == 0)
		return;

	strings = ealloc(nstrings * sizeof(char *));
	/* add strings to strings in descending order of count, so that the most
	 * commonly-used strings are represented most efficiently as LEB128 ints
	 * yes, this is O(n^2). it does not matter */
	for (; maxcount > 0; maxcount--)
		for (s = strset; s != NULL; s = s->next)
			if (s->count == maxcount)
				strings[stri++] = s->str;
}

static void encodebyte(char byte) {
	buf = bufputc(buf, byte);
}

/* LEB128-encode an unsigned int */
static void encodeint(size_t i) {
	do {
		char byte = (i & 0x7f);
		i >>= 7;
		if (i != 0)
			byte |= 0x80;
		encodebyte(byte);
	} while (i != 0);
}

/* encode a string as its LEB128-encoded index in the strings array */
static void encodestr(char *str) {
	size_t i;
	for (i = 0; i < nstrings; i++) {
		if (streq(str, strings[i])) {
			encodeint(i);
			return;
		}
	}
	panic("encodestr: '%s' not found in strings", str);
}

static void encodetree(Tree *tree) {
	if (tree == NULL) {
		encodebyte(DUMP_TREE_NULL);
		return;
	}

	/* specially encode nList trees of length <= DUMP_TREE_LIST_MAX */
	if (tree->kind == nList) {
		Tree *tp = tree;
		size_t len = 0;
		while (tp != NULL && tp->kind == nList) {
			len++;
			tp = tp->u[1].p;
		}
		if (tp == NULL && len >= 1 && len <= DUMP_TREE_LIST_MAX) {
			encodebyte(DUMP_TREE_LIST_BASE + len);
			ntree2 += len;
			for (tp = tree; tp != NULL; tp = tp->u[1].p)
				encodetree(tp->u[0].p);
			return;
		}
	}

	encodebyte(DUMP_TREE_BASE + tree->kind);
	switch (tree->kind) {
	case nWord: case nQword: case nPrim:
		ntree1++;
		encodestr(tree->u[0].s);
		break;
	case nCall: case nThunk: case nVar:
		ntree1++;
		encodetree(tree->u[0].p);
		break;
	case nAssign: case nConcat: case nClosure: case nFor:
	case nLambda: case nLet: case nList: case nLocal:
	case nVarsub: case nMatch: case nExtract:
		ntree2++;
		encodetree(tree->u[0].p);
		encodetree(tree->u[1].p);
		break;
	default:
		panic("encodetree: bad node kind %d", tree->kind);
	}
}

static void encodelist(List *list) {
	size_t len;
	if (list == NULL) {
		encodeint(0);
		return;
	}
	len = length(list);
	encodeint(len);
	nlist += len;

	for (; list != NULL; list = list->next) {
		Term *t = list->term;
		nterm++;
		if (t->str != NULL) {
			encodebyte(DUMP_TERM_STR);
			encodestr(t->str);
		} else {
			nclosure++;
			if (t->closure->binding != NULL) {
				encodebyte(DUMP_TERM_BINDING_CLO);
				encodeint(findbinding(t->closure->binding));
			} else {
				encodebyte(DUMP_TERM_CLO);
			}
			encodetree(t->closure->tree);
		}
	}
}

typedef struct Bincomment Bincomment;
struct Bincomment {
	size_t offset;
	char *comment;
	Bincomment *next;
};
Bincomment *comments;

static void addcomment(char *str) {
	Bincomment *cp;
	if (comments == NULL) {
		cp = comments = ealloc(sizeof(Bincomment));
	} else {
		for (cp = comments; cp->next != NULL; cp = cp->next)
			;
		cp->next = ealloc(sizeof(Bincomment));
		cp = cp->next;
	}
	cp->comment = str;
	cp->offset = buf->current;
	cp->next = NULL;
}

static void encodebinding(Binding *b) {
	addcomment(b->name);
	encodestr(b->name);
	encodeint(findbinding(b->next));
	encodelist(b->defn);
}

static void encodedef(char *key, Var *var) {
	ndefs++;
	addcomment(key);
	encodestr(key);
	encodelist(var->defn);
}

static void encodefunctions(void UNUSED *ignore, char *key, void *value) {
	if (hasprefix(key, "fn-"))
		encodedef(key, value);
}

static void encodesettors(void UNUSED *ignore, char *key, void *value) {
	if (hasprefix(key, "set-"))
		encodedef(key, value);
}

static void encodevariables(void UNUSED *ignore, char *key, void *value) {
	if (!hasprefix(key, "fn-") && !hasprefix(key, "set-"))
		encodedef(key, value);
}

static void mkbinbuffer(void) {
	BindingSet *bp;
	buf = openbuffer(4096);

	for (bp = bindingset; bp != NULL; bp = bp->next)
		encodebinding(bp->binding);

	dictforall(vars, encodefunctions, NULL);
	dictforall(vars, encodesettors, NULL);
	dictforall(vars, encodevariables, NULL);
}


/*
 * functions to take the built data structures and dump them as C source
 */

static void dumpchar(unsigned char c) {
	switch (c) {
	case '\a':	print("'\\a'");		break;
	case '\b':	print("'\\b'");		break;
	case '\f':	print("'\\f'");		break;
	case '\n':	print("'\\n'");		break;
	case '\r':	print("'\\r'");		break;
	case '\t':	print("'\\t'");		break;
	case '\'':	print("'\\''");		break;
	case '\\':	print("'\\\\'");	break;
	default:	print(isprint(c) ? "'%c'" :"%d", c); break;
	}
	print(",");
}

static void dumpstrings(void) {
	size_t i;
	print("static const char initial_strings[] = {\n");
	if (nstrings == 0) {
		print("\t0 /* empty */\n};\n\n");
		return;
	}
	for (i = 0; i < nstrings; i++) {
		unsigned char *s = (unsigned char *)strings[i];
		print("\t/* %d */ ", i);
		for (; *s != '\0'; s++)
			dumpchar(*s);
		print("0,\n");
	}
	print("};\n\n");
}

static void dumpbinbuffer(void) {
	size_t i, col = 0;
	Bincomment *cp = comments;
	print("static const unsigned char initial_bin[] = {\n");
	if (buf->current == 0) {
		print("\t0 /* empty */\n};\n\n");
		return;
	}
	for (i = 0; i < buf->current; i++) {
		if (cp != NULL && i == cp->offset) {
			if (col != 0) {
				print("\n");
				col = 0;
			}
			print("\t/* %s */\n", cp->comment);
			cp = cp->next;
		}
		print("%s", col == 0 ? "\t" : " ");
		print("0x%02ux,", (unsigned char) buf->str[i]);
		col++;
		if (col == 12 || i == buf->current - 1) {
			print("\n");
			col = 0;
		}
	}
	print("};\n\n");
}


/*
 * top-level
 */

static void printheader(List *title) {
	print("/* %L */\n\n#include \"es.h\"\n\n#include \"dump.h\"\n\n", title, " ");
}

extern void runinitial(void) {
	List *title = runfd(0, "initial.es", 0);

	gcdisable();

	mkauxstructures();
	mkbinbuffer();

	printheader(title);
	dumpstrings();
	dumpbinbuffer();

	print("static const Image initial = {\n");
	print("\tinitial_strings,\n");
	print("\tinitial_bin,\n");
	print("\t%uld,\t/* nstrings */\n", (unsigned long) nstrings);
	print("\t%uld,\t/* binlen */\n", (unsigned long) buf->current);
	print("\t%uld,\t/* nbindings */\n", (unsigned long) nbindings);
	print("\t%uld,\t/* ndefs */\n", (unsigned long) ndefs);
	print("\t%uld,\t/* ntree1 */\n", (unsigned long) ntree1);
	print("\t%uld,\t/* ntree2 */\n", (unsigned long) ntree2);
	print("\t%uld,\t/* nclosure */\n", (unsigned long) nclosure);
	print("\t%uld,\t/* nterm */\n", (unsigned long) nterm);
	print("\t%uld,\t/* nlist */\n", (unsigned long) nlist);
	print("};\n\n");

	print("extern void runinitial(void) {\n");
	print("\tloadinitial(&initial);\n");
	print("}\n");

	exit(0);
}
