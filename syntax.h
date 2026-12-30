/* syntax.h -- abstract syntax tree interface ($Revision: 1.1.1.1 $) */

#define	CAR	u[0].p
#define	CDR	u[1].p

#include "token.h"

/* tree.c */

extern Tree *mk(NodeKind VARARGS);	/* palloc a tree node */


/* syntax.c */

extern Tree errornode;

extern Tree *treecons(Tree *car, Tree *cdr);
extern Tree *treeconsend(Tree *p, Tree *q);
extern Tree *treeappend(Tree *head, Tree *tail);
extern Tree *thunkify(Tree *tree);

extern Tree *prefix(char *s, Tree *t);
extern Tree *backquote(Tree *ifs, Tree *body);
extern Tree *flatten(Tree *t, char *sep);
extern Tree *fnassign(Tree *name, Tree *defn);
extern Tree *mklambda(Tree *params, Tree *body);
extern Tree *mkseq(char *op, Tree *t1, Tree *t2);
extern Tree *mkpipe(Tree *t1, int outfd, int infd, Tree *t2);

extern Tree *mkclose(int fd);
extern Tree *mkdup(int fd0, int fd1);
extern Tree *redirect(Parser *p, Tree *t);
extern Tree *mkredir(Parser *p, Tree *cmd, Tree *file);
extern Tree *mkredircmd(char *cmd, int fd);
extern Tree *redirappend(Tree *t, Tree *r);
extern Tree *firstprepend(Tree *first, Tree *args);

extern Tree *mkmatch(Parser *p, Tree *subj, Tree *cases);

/* heredoc.c */

extern Boolean readheredocs(Parser *p, Boolean endfile);
extern Boolean queueheredoc(Parser *p, Tree *t);
