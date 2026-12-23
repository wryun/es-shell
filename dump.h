/* dump.h -- binary encoded memory format for esdump and load.c */

/*
 * The binary format is a fairly simple mapping from the in-memory
 * datastructures.
 *
 * All integers (all of which are unsigned) are LEB128-encoded.
 * Strings are represented by their LEB128-encoded index in the strings array.
 * Lists are
 *    [LEB128 length, Term, Term, ...]
 * Terms are either
 *    [DUMP_TERM_STR, str] for a string Term, or
 *    [DUMP_TERM_CLO, Tree] for a Closure Term.  Top-level Bindings are not yet
 *                          supported.
 * Trees are either
 *    [DUMP_TREE_NULL] for NULL, or
 *    [DUMP_TREE_BASE + nKind, Tree] for tree1s, or
 *    [DUMP_TREE_BASE + nKind, Tree, Tree] for tree2s.
 *
 * The top-level `bin' is a sequence of definitions of the form
 *    [str, List] for the name and value, respectively.
 */

enum {DUMP_TERM_STR, DUMP_TERM_CLO};

enum {
	DUMP_TREE_NULL		= 0x00,
	DUMP_TREE_BASE		= 0x01,
	DUMP_TREE_LIST_BASE	= 0x40,
	DUMP_TREE_LIST_MAX	= 31
};

typedef struct Image Image;
struct Image {
	const char *strings;		/* array of NUL-terminated strings */
	const unsigned char *bin;	/* binary AST+binding+def data */
	size_t nstrings, binlen;	/* number of strings, byte len of bin */

	/* these fields are counts of each structure used to determine the size
	 * of the arena into which the binary data will be unpacked */
	size_t ndefs, nbindings, ntree1, ntree2, nclosure, nterm, nlist;
};

extern void loadinitial(const Image *img);
