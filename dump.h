/* dump.h -- binary encoded memory format for esdump and load.c */

enum {DUMP_TERM_STR, DUMP_TERM_CLO};

enum {
	DUMP_TREE_NULL	= 0x00,
	DUMP_TREE_BASE	= 0x01,
	/* DUMP_TREE_LIST_BASE	= 0x40 */	/* TODO */
};

typedef struct Image Image;
struct Image {
	char *strings;			/* array of NUL-terminated strings */
	unsigned char *bin;		/* binary AST+binding+def data */
	size_t nstrings, binlen;	/* number of strings, byte len of bin */

	/* these fields are counts of each structure used to determine the size
	 * of the arena into which the binary data will be unpacked */
	size_t ndefs, nbindings, ntree1, ntree2, nclosure, nterm, nlist;
};

extern void loadinitial(Image *img);
