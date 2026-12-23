/* load.c -- binary image decoder for initial.es */

#include "es.h"
#include "dump.h"
#include "term.h"


/* duplicated from gc.c */
#define ALIGN(n)	(((n) + sizeof (void *) - 1) &~ (sizeof (void *) - 1))

struct Loader {
	const Image *img;			/* source data */
	const unsigned char *bcur, *bend;	/* binary encoded data cursor & end */
	const char **strings;			/* string[]: id -> char (built-in) */
	Binding *bindings;			/* first binding in memory space */
	char *acur, *aend;			/* memory space cursor & end */
};

/* bump-allocated arena & helpers */
static void *bumpalloc(struct Loader *ld, size_t n) {
	size_t aligned = ALIGN(n);
	void *p = ld->acur;
	assert(ld->acur + aligned <= ld->aend);
	ld->acur += aligned;
	return p;
}

/* readers + decoders */

static unsigned int readbyte(struct Loader *ld) {
	assert(ld->bcur < ld->bend);
	return *ld->bcur++;
}

/* LEB128-decode an unsigned int */
static size_t readint(struct Loader *ld) {
	size_t v = 0;
	unsigned int shift = 0, byte = 0;
	do {
		byte = readbyte(ld);
		v |= ((size_t) (byte & 0x7f)) << shift;
		shift += 7;
	} while ((byte & 0x80) != 0);
	return v;
}

static char *readstr(struct Loader *ld) {
	size_t pos = readint(ld);
	assert(pos < ld->img->nstrings);
	return (char *) ld->strings[pos];
}

static Binding *readbinding(struct Loader *ld) {
	size_t pos = readint(ld);
	if (pos == 0)
		return NULL;
	pos--;
	assert(pos < ld->img->nbindings);
	return &ld->bindings[pos];
}

static Tree *decodetree(struct Loader *ld) {
	NodeKind kind;
	Tree *node;
	unsigned int op = readbyte(ld);

	if (op == DUMP_TREE_NULL)
		return NULL;

	/* decode specially-encoded nList tree */
	if (op > DUMP_TREE_LIST_BASE
			&& op <= DUMP_TREE_LIST_BASE + DUMP_TREE_LIST_MAX) {
		size_t i, len = op - DUMP_TREE_LIST_BASE;
		Tree *head = NULL, **tailp = &head;
		for (i = 0; i < len; i++) {
			Tree *t = bumpalloc(ld, offsetof(Tree, u[2]));
			t->kind   = nList;
			t->u[0].p = decodetree(ld);
			t->u[1].p = NULL;
			*tailp = t;
			tailp = &t->u[1].p;
		}
		return head;
	}

	switch ((kind = (NodeKind) (op - DUMP_TREE_BASE))) {
	case nWord: case nQword: case nPrim:
		node = bumpalloc(ld, offsetof(Tree, u[1]));
		node->kind = kind;
		node->u[0].s = readstr(ld);
		return node;
	case nCall: case nThunk: case nVar:
		node = bumpalloc(ld, offsetof(Tree, u[1]));
		node->kind = kind;
		node->u[0].p = decodetree(ld);
		return node;
	default: /* assume Tree2 */
		node = bumpalloc(ld, offsetof(Tree, u[2]));
		node->kind = kind;
		node->u[0].p = decodetree(ld);
		node->u[1].p = decodetree(ld);
		return node;
	}
}

static Term *decodeterm(struct Loader *ld) {
	Term *term = bumpalloc(ld, sizeof(Term));
	char tag = readbyte(ld);
	switch (tag) {
	case DUMP_TERM_STR:
		term->str = readstr(ld);
		term->closure = NULL;
		break;
	case DUMP_TERM_BINDING_CLO: case DUMP_TERM_CLO:
		term->str = NULL;
		term->closure = bumpalloc(ld, sizeof(Closure));
		term->closure->binding = tag == DUMP_TERM_CLO ? NULL : readbinding(ld);
		term->closure->tree = decodetree(ld);
		break;
	default:
		panic("loadinitial: bad term tag %ux", tag);
	}
	return term;
}

static List *decodelist(struct Loader *ld) {
	size_t i, len = readint(ld);
	List *head = NULL, **tailp = &head;
	for (i = 0; i < len; i++) {
		List *node = bumpalloc(ld, sizeof(List));
		node->term = decodeterm(ld);
		*tailp = node;
		tailp = &node->next;
	}
	*tailp = NULL;
	return head;
}


/* loadinitial -- unpack an Image into an arena and perform its definitions */

extern void loadinitial(const Image *img) {
	size_t i, asize;
	struct Loader ld;

	ld.img = img;
	ld.bcur = img->bin;
	ld.bend = img->bin + img->binlen;

	asize = img->ntree1 * ALIGN(offsetof(Tree, u[1]))
		     + img->ntree2 * ALIGN(offsetof(Tree, u[2]))
		     + img->nbindings * ALIGN(sizeof(Binding))
		     + img->nclosure * ALIGN(sizeof(Closure))
		     + img->nterm * ALIGN(sizeof(Term))
		     + img->nlist * ALIGN(sizeof(List));

	if (asize == 0)
		return;

	ld.acur = ealloc(asize);
	ld.aend = ld.acur + asize;

	/* load up auxiliary string reference array */
	ld.strings = img->nstrings == 0 ? NULL : ealloc(img->nstrings * sizeof(char *));
	if (img->nstrings > 0) {
		const char *p = img->strings;
		for (i = 0; i < img->nstrings; i++) {
			ld.strings[i] = p;
			p += strlen(p) + 1;
		}
	}

	/* load up bindings */
	ld.bindings = img->nbindings == 0 ? NULL
		    : bumpalloc(&ld, img->nbindings * sizeof(Binding));
	for (i = 0; i < img->nbindings; i++) {
		ld.bindings[i].name = readstr(&ld);
		ld.bindings[i].next = readbinding(&ld);
		ld.bindings[i].defn = decodelist(&ld);
		/* weird hack which enables mutable top-level `let` */
		globalroot(&ld.bindings[i].defn);
	}

	/* load up and apply definitions */
	for (i = 0; i < img->ndefs; i++) {
		char *name = readstr(&ld);
		List *val = decodelist(&ld);
		vardef(name, NULL, val);
	}

	/* make sure we got all our counts right */
	assert(ld.acur == ld.aend);
	assert(ld.bcur == ld.bend);

	if (ld.strings != NULL)
		efree(ld.strings);
}
