#include <ast.h>
#include <stdio.h>

extern int main(int argc, char *argv[]);

int main(int argc, char *argv[]) {
	(void) argc; (void) argv;
	AstNode needs_string = ast_param(VALUETYPE_STR);
	AstNode puts = ast_function("puts", &needs_string, NULL);

	AstNode constant_Hi = ast_string("Hi!");
	AstNode call = ast_functioncall("puts", &constant_Hi);

	AstNode main_func = ast_function("main", NULL, &call);
	puts.next = &main_func;

	ast_render_to_console(puts);
	return 0;
}
