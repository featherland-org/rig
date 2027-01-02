#include <ast.h>
#include <stdio.h>

extern int main(int argc, char *argv[]);

int main(int argc, char *argv[]) {
	(void) argc; (void) argv;
	AstNode needs_string = ast_param(VALUETYPE_STR);
	AstNode puts_fn = ast_function("puts", &needs_string, NULL);

	AstNode constant_Hi = ast_string("Hi!");
	AstNode constant_world = ast_string("world");
	constant_Hi.next = &constant_world;
	AstNode call = ast_functioncall("puts", &constant_Hi);

	AstNode main_func = ast_function("main", NULL, &call);
	puts_fn.next = &main_func;

	puts(".intel_syntax noprefix\n");
	ast_print_assembler_experimental(puts_fn);
	return 0;
}
