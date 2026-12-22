/* open.c -- to insulate <fcntl.h> from the rest of es ($Revision: 1.1.1.1 $) */

#define	REQUIRE_FCNTL	1

#include "es.h"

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

extern int setminfd(int fd) {
	int e, dup;
	if (fd < 0 || fd >= MINFD)
		return fd;
	dup = fcntl(fd, F_DUPFD, MINFD);
	e = errno;
	close(fd);
	errno = e;
	return dup;
}

extern int setcloexec(int fd) {
	int e, flags, result;
	flags  = (fd >= 0)     ? fcntl(fd, F_GETFD) : -1;
	result = (flags != -1) ? fcntl(fd, F_SETFD, flags | FD_CLOEXEC) : -1;
	if (result != -1)
		return result;
	e = errno;
	close(fd);
	errno = e;
	return -1;
}

/* open /dev/tty with O_NONBLOCK */
extern int opentty(void) {
	return open("/dev/tty", O_RDWR|O_NONBLOCK);
}
