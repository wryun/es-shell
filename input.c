/* input.c -- read input from files or strings ($Revision: 1.2 $) */

#define	REQUIRE_STAT	1

#include "es.h"
#include "gc.h"
#include "input.h"

/*
 * constants
 */

#define	BUFSIZE		((size_t) 4096)		/* buffer size to fill reads into */


/*
 * globals
 */

static Input *input = NULL;


/*
 * errors and warnings
 */

/* locate -- identify where an error came from */
static const char *locate(Input *in, const char *s, int offset) {
	return (in->runflags & run_interactive)
		? pstr("%s", s)
		: pstr("%s:%d: %s", in->name, in->lineno + offset, s);
}

/* yyerror -- yacc error entry point */
extern void yyerror(Parser *p, const char *s) {
	if (p->error == NULL)	/* first error is generally the most informative */
		p->error = locate(p->input, s, 0);
}


/*
 * getting and ungetting characters
 */

/* read a BUFSIZE chunk of script from Input.
 * this should be user-accessible through $&read or something. */
static char *readchunk(Input *in) {
	int nread, lineno = in->newline ? 1 : 0;
	char readbuf[BUFSIZE], *s = readbuf, *zp, *np = s;
	Buffer *buf;
	do {
		nread = read(in->fd, s, BUFSIZE);
		SIGCHK();
	} while (nread == -1 && errno == EINTR);
	if (nread == -1)
		fail("$&parse", "%s: %s", in->name, esstrerror(errno));
	if (nread == 0)
		return NULL;
	buf = openbuffer(nread);
	while ((zp = memchr(s, '\0', nread)) != NULL) {
		np = s;
		while ((np = memchr(np, '\n', zp - np)) != NULL) {
			lineno++;
			np++;
		}
		eprint("%s\n", locate(in, "null character ignored", lineno));
		buf = bufncat(buf, s, zp - s);
		nread -= zp - s + 1;
		s = zp + 1;
	}
	buf = bufncat(buf, s, nread);
	return sealcountedbuffer(buf);
}

/* fill -- fill input buffer by running a command */
static int fill(Parser *p) {
	char *read = "";
	size_t nread;
	Input *in = p->input;

	assert(in->buf == in->bufend);

	if (p->reader != NULL) {
		List *result = eval(p->reader, NULL, 0);
		if (result != NULL)
			read = str("%L\n", result, " ");
	} else if (in->fd != -1)
		read = readchunk(in);
	if (read == NULL || *read == '\0') {	/* eof */
		in->eof = TRUE;
		return EOF;
	}
	if ((nread = strlen(read)) > in->buflen) {
		in->bufbegin = erealloc(in->bufbegin, nread);
		in->buflen = nread;
	}
	memcpy(in->bufbegin, read, nread);

	in->buf = in->bufbegin;
	in->bufend = &in->buf[nread];

	return *in->buf++;
}

/* get -- get a character, filter out nulls */
extern int get(Parser *p) {
	int c;
	Input *in = p->input;
	if (p->ungot > 0)
		return p->unget[--p->ungot];
	c = in->buf < in->bufend ? *in->buf++ : fill(p);
	if (c != EOF) {
		if (in->newline) {
			in->lineno++;
			in->newline = FALSE;
		}
		if (in->runflags & run_echoinput) {
			char buf = (char)c;
			ewrite(fdmap(2), &buf, 1);
		}
	}
	if (c == '\n')
		in->newline = TRUE;
	return c;
}

/* unget -- push back one character */
extern void unget(Parser *p, int c) {
	assert(p->ungot < MAXUNGET);
	p->unget[p->ungot++] = c;
}

static void initbuf(Input *in) {
	const char *initial = in->str;
	if (initial != NULL && *initial != '\0') {
		in->buflen = strlen(initial);
		in->bufbegin = in->buf = ealloc(in->buflen);
		memcpy(in->buf, initial, in->buflen);
		in->bufend = in->bufbegin + in->buflen;
	} else {
		in->buflen = BUFSIZE;
		in->bufbegin = in->buf = in->bufend = ealloc(in->buflen);
	}
}

/*
 * parse -- wrapper around yyparse()
 */
extern Tree *parse(List *reader) {
	volatile int result, ticket = UNREGISTERED;
	int fd = -1;
	Parser p;
	void *oldpspace;
	List *volatile readexception = NULL;

	if (input == NULL)	/* possible, e.g., from settors during startup */
		fail("$&parse", "no input source");
	if (input->eof) {
		input->eof = FALSE;
		throw(mklist(mkstr("eof"), NULL));
	}

	if (reader != NULL) {
		if (input->fd == -1) {
			if ((fd = eopen("/dev/null", oOpen)) == -1)
				fail("$&parse", "/dev/null: %s", esstrerror(errno));
		} else {
			if ((fd = dup(input->fd)) == -1 && errno != EBADF)
				fail("$&parse", "%s: %s", input->name, esstrerror(errno));
		}
	}

	memzero(&p, sizeof (Parser));
	p.input = input;
	p.reader = reader;
	RefAdd(p.reader);
	p.space = createpspace();
	oldpspace = setpspace(p.space);

	inityy(&p);
	p.tokenbuf = ealloc(p.bufsize);

	if (reader != NULL)
		ticket = (fd == -1) ? defer_close(TRUE, 0) : defer_mvfd(TRUE, fd, 0);

	ExceptionHandler

		result = yyparse(&p);

	CatchException (e)

		readexception = e;

	EndExceptionHandler

	undefer(ticket);
	RefRemove(p.reader);
	efree(p.tokenbuf);

	if (result || p.error != NULL || readexception != NULL) {
		assert(p.error != NULL || readexception != NULL);
		Ref(const char *, e, p.error != NULL ? str("%s", p.error) : NULL);
		pseal(NULL);
		setpspace(oldpspace);
		if (e != NULL)
			fail("$&parse", "%s", e);
		else
			throw(readexception);
		RefEnd(e);
	}

	assert(p.ungot == 0);
	Ref(Tree *, tree, pseal(p.tree));
	setpspace(oldpspace);
#if LISPTREES
	if (input->runflags & run_lisptrees)
		eprint("%B\n", tree);
#endif
	RefReturn(tree);
}


/*
 * the input loop
 */

/* cleanup -- clean up after an input source */
static void cleanup(Input *in) {
	efree(in->bufbegin);
	if (in->fd != -1) {
		unregisterfd(&in->fd);
		close(in->fd);
	}
}

/* runinput -- run from an input source */
extern List *runinput(Input *in, int runflags) {
	volatile int flags = runflags;
	List * volatile result = NULL;
	List *repl, *dispatch;
	Push push;
	Input *prev = input;
	const char *dispatcher[] = {
		"fn-%eval-noprint",
		"fn-%eval-print",
		"fn-%noeval-noprint",
		"fn-%noeval-print",
	};

	initbuf(in);
	flags &= ~eval_inchild;
	in->runflags = flags;
	input = in;

	ExceptionHandler

		dispatch
	          = varlookup(dispatcher[((flags & run_printcmds) ? 1 : 0)
					 + ((flags & run_noexec) ? 2 : 0)],
			      NULL);
		if (flags & eval_exitonfalse) {
			dispatch = mklist(mkstr("%exit-on-false"), dispatch);
			flags &= ~eval_exitonfalse;
		} else if (flags & eval_throwonfalse) {
			dispatch = mklist(mkstr("%exit-on-false"), dispatch);
			flags &= ~eval_throwonfalse;
		}
		varpush(&push, "fn-%dispatch", dispatch);

		repl = varlookup((flags & run_interactive)
				   ? "fn-%interactive-loop"
				   : "fn-%batch-loop",
				 NULL);
		result = (repl == NULL)
				? prim("batchloop", NULL, flags)
				: eval(repl, NULL, flags);

		varpop(&push);

	CatchException (e)

		cleanup(input);
		input = prev;
		throw(e);

	EndExceptionHandler

	cleanup(input);
	input = prev;
	return result;
}


/*
 * pushing new input sources
 */

/* runfd -- run commands from a file descriptor */
extern List *runfd(int fd, const char *name, int flags) {
	Input in;
	List *result;

	memzero(&in, sizeof (Input));
	in.lineno = 1;
	in.fd = fd;
	registerfd(&in.fd, fd_closeonfork);
	in.name = (name == NULL) ? str("fd %d", fd) : name;

	RefAdd(in.name);
	result = runinput(&in, flags);
	RefRemove(in.name);

	return result;
}

/* runstring -- run commands from a string */
extern List *runstring(const char *str, int flags) {
	Input in;
	List *result;

	assert(str != NULL);

	memzero(&in, sizeof (Input));
	in.fd = -1;
	in.lineno = 1;
	in.name = str;
	in.str = str;

	RefAdd(in.name);
	RefAdd(in.str);
	result = runinput(&in, flags);
	RefRemove(in.str);
	RefRemove(in.name);
	return result;
}

/* parseinput -- turn an input source into a tree */
extern Tree *parseinput(Input *in) {
	Tree * volatile result = NULL;
	Input *prev = input;

	initbuf(in);
	in->runflags = 0;
	input = in;

	ExceptionHandler
		result = parse(NULL);
		if (!in->eof)
			fail("$&parse", "more than one value in term");
	CatchException (e)
		cleanup(input);
		input = prev;
		throw(e);
	EndExceptionHandler

	cleanup(input);
	input = prev;
	return result;
}

/* parsestring -- turn a string into a tree; must be exactly one tree */
extern Tree *parsestring(const char *str) {
	Input in;
	Tree *result;

	assert(str != NULL);

	memzero(&in, sizeof (Input));
	in.fd = -1;
	in.lineno = 1;
	in.name = str;
	in.str = str;

	RefAdd(in.name);
	RefAdd(in.str);
	result = parseinput(&in);
	RefRemove(in.str);
	RefRemove(in.name);
	return result;
}

/* isinteractive -- is the innermost input source interactive? */
extern Boolean isinteractive(void) {
	return input == NULL ? FALSE : ((input->runflags & run_interactive) != 0);
}

/* isfromfd -- is the innermost input source reading from a file descriptor? */
extern Boolean isfromfd(void) {
	return input == NULL ? FALSE : (input->fd >= 0);
}
