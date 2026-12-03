/* open.c -- to insulate <fcntl.h> from the rest of es ($Revision: 1.1.1.1 $) */

#define	REQUIRE_FCNTL	1

#include "es.h"

#if NeXT
extern int open(const char *, int, ...);
#endif

#define	MINFD	3


/*
 * Opens a file with the necessary flags.  Assumes the following order:
 *	typedef enum {
 *		oOpen, oCreate, oAppend, oReadCreate, oReadTrunc oReadAppend
 *	} OpenKind;
 */

static int mode_masks[] = {
	O_RDONLY,			/* oOpen */
	O_WRONLY | O_CREAT | O_TRUNC,	/* oCreate */
	O_WRONLY | O_CREAT | O_APPEND,	/* oAppend */
	O_RDWR   | O_CREAT,		/* oReadWrite */
	O_RDWR   | O_CREAT | O_TRUNC,	/* oReadCreate */
	O_RDWR   | O_CREAT | O_APPEND,	/* oReadAppend */
};

extern int eopen(char *name, OpenKind k) {
	assert((unsigned) k < arraysize(mode_masks));
	return open(name, mode_masks[k], 0666);
}

/* opendevzero -- open /dev/zero with FD_CLOEXEC on an fd at least MINFD */
extern int opendevzero(void) {
	static int devzero = -1;
	if (devzero == -1) {
		int e, dup, flags;
		devzero = open("/dev/zero", O_RDONLY);
		if (devzero == -1)
			return devzero;
		dup = fcntl(devzero, F_DUPFD, MINFD);
		e = errno;
		close(devzero);
		errno = e;
		devzero = dup;
		if (devzero == -1)
			return devzero;

		flags = fcntl(devzero, F_GETFD);
		if (flags == -1) {
			e = errno;
			close(devzero);
			errno = e;
			devzero = -1;
			return devzero;
		}
		flags |= FD_CLOEXEC;
		fcntl(devzero, F_SETFD, flags);
	}
	return devzero;
}

extern int opentty(void) {
	int e = 0, old, fd = 2;
	if (isatty(fd))
		return fcntl(fd, F_DUPFD, MINFD);
	old = open("/dev/tty", O_RDWR|O_NONBLOCK);
	fd = fcntl(old, F_DUPFD, MINFD);
	if (fd == -1)
		e = errno;
	close(old);
	if (e != 0)
		errno = e;
	assert(fd < 0 || fd >= MINFD);
	return fd;
}
