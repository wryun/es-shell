/* dump.c -- serialize es' initial state as a binary image */

#include "es.h"
#include "gc.h"
#include "dump.h"
#include "var.h"
#include "term.h"

/*
 * TODO: commentary
 */

/*
 * intermediate data structures
 */

static char **strings;	/* array of strings */
static Buffer *buf;	/* buffer containing binary-encoded assignments */

/* various counters. the first two are required for accurate decoding, while the
 * remainder are used to size the memory space for the decoded data */
static size_t nstrings, ndefs;
static size_t nbindings, ntree1, ntree2, nclosure, nterm, nlist;


/*
 * functions to build the intermediate data structures from C vars
 */

typedef struct RefSet RefSet;
struct RefSet {
	char *str;
	size_t count;
	RefSet *next;
};
RefSet *set = NULL;

static void addstring(char *str) {
	RefSet *s;
	for (s = set; s != NULL; s = s->next) {
		if (streq(s->str, str)) {
			s->count++;
			return;
		}
	}
	s = set;
	set = ealloc(sizeof(RefSet));
	set->str = str;
	set->count = 1;
	set->next = s;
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

static void scanlist(List *list) {
	for (; list != NULL; list = list->next) {
		Term *t = list->term;
		if (t->str != NULL) {
			addstring(t->str);
		} else {
			if (t->closure->binding != NULL)
				panic("scanlist: top-level lexical bindings not supported"); /* TODO */
			scantree(t->closure->tree);
		}
	}
}

static void findstrings(void UNUSED *ignore, char *key, void *value) {
	addstring(key);
	scanlist(((Var *)value)->defn);
}

static void mkstrings(void) {
	RefSet *s;
	size_t maxcount = 0, stri = 0;
	dictforall(vars, findstrings, NULL);
	for (s = set; s != NULL; s = s->next) {
		nstrings++;
		if (s->count > maxcount)
			maxcount = s->count;
	}
	strings = ealloc(nstrings * sizeof(char *));
	/* add strings to strings in descending order of count
	 * yes, this is O(n^2). it does not matter */
	for (; maxcount > 0; maxcount--)
		for (s = set; s != NULL; s = s->next)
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

static void encodestr(char *str) {
	size_t i;
	for (i = 0; i < nstrings; i++) {
		if (streq(str, strings[i])) {
			encodeint(i);
			return;
		}
	}
	panic("stringpos: '%s' not found in strings", str);
}

static void encodetree(Tree *tree) {
	if (tree == NULL) {
		encodebyte(DUMP_TREE_NULL);
		return;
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
			assert(t->closure->binding == NULL);	/* TODO */
			nclosure++;
			encodebyte(DUMP_TERM_CLO);
			encodetree(t->closure->tree);
		}
	}
}

static void encodedef(char *key, Var *var) {
	ndefs++;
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
	buf = openbuffer(4096);
	dictforall(vars, encodefunctions, NULL);
	dictforall(vars, encodesettors, NULL);
	dictforall(vars, encodevariables, NULL);
}


/*
 * functions to take the built data structures and dump them as C source
 */

static void dumpstrings(void) {
	size_t i;
	print("static char initial_strings[] = {\n");
	if (nstrings == 0) {
		print("\t0 /* empty */\n};\n\n");
		return;
	}
	for (i = 0; i < nstrings; i++) {
		const unsigned char *s = (const unsigned char *)strings[i];
		print("\t/* %uld: %s */ ", i, s);
		/* TODO: make this nicer */
		for (; *s != '\0'; s++)
			print("0x%ux,", *s);
		print("0,\n");
	}
	print("};\n\n");
}

static void dumpbinbuffer(void) {
	size_t i, col = 0;
	print("static unsigned char initial_bin[] = {\n");
	if (buf->current == 0) {
		print("\t0 /* empty */\n};\n\n");
		return;
	}
	for (i = 0; i < buf->current; i++) {
		/* TODO: format this nicely, with line breaks & commented var
		 * names */
		print("%s", col++ == 0 ? "\t": " ");
		print("0x%ux,", (unsigned char) buf->str[i]);
		if (col == 12) {
			print("\n");
			col = 0;
		}
	}
	print("\n};\n\n");
}


/*
 * top-level
 */

static void printheader(List *title) {
	print("/* %L */\n\n#include \"es.h\"\n#include \"dump.h\"\n\n", title, " ");
}

extern void runinitial(void) {
	List *title = runfd(0, "initial.es", 0);
	Buffer *buf = openbuffer(4096);

	gcdisable();

	mkstrings();
	mkbinbuffer();

	printheader(title);
	dumpstrings();
	dumpbinbuffer();

	print("static Image initial = {\n");
	print("\tinitial_strings,\n");
	print("\tinitial_bin,\n");
	print("\t%uld,\t/* nstrings */\n", (unsigned long) nstrings);
	print("\t%uld,\t/* binlen */\n", (unsigned long) buf->current);
	print("\t%uld,\t/* ndefs */\n", (unsigned long) ndefs);
	print("\t%uld,\t/* nbindings */\n", (unsigned long) nbindings);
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
