#include <config.h>
#include <stdio.h>
#include <string.h>

extern int ast_main(int argc, char *argv[]);
extern int install_main(int argc, char *argv[]);

int main(int argc, char *argv[]) {
	if (strrchr(argv[0], '/')) argv[0] = strrchr(argv[0], '/') + 1;
	if (!strcmp(argv[0], "rig") && argc < 2) {
		printf("rig v%s multi-call binary.\nTODO: Display actual usage\n", RIG_VERSION);
		return 0;
	}
	if (argc > 1 && !strcmp(argv[1], "install"))
		return install_main(argc, argv);

	if (!strncmp(argv[0], "rig-", 4)) argv[0] += 4;
	if (!strcmp(argv[0], "rig")) { argv++; argc--; }

	if (!strcmp(argv[0], "ast")) return ast_main(argc, argv);
	puts("rig: applet not found");
	return 127;
}
