#include <stdio.h>
#include <string.h>
#include <unistd.h>

extern int install_main(int argc, char *argv[]);
static int (*make_link)(const char *__from, const char *__to);

int install_main(int argc, char *argv[]) {
	(void) argc; (void) argv;
	if (argc > 2 && !strcmp(argv[1], "--symlink"))
		make_link = symlink;
	else
		make_link = link;

	int error = 0;
	error |= make_link(argv[0], "cc");
	error |= make_link(argv[0], "ld");
	error |= make_link(argv[0], "ar");
	error |= make_link(argv[0], "ast");
	perror("creating links");
	return error;
}
