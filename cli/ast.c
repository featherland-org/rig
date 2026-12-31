#include <ast.h>
#include <stdio.h>

static void vm_puts(AstNode *);
extern int main(int argc, char *argv[]);

int main(int argc, char *argv[]) {
	(void) argc; (void) argv;
	AstNode constant_Hi = ast_string("Hi!");
	AstNode needs_string = ast_param(VALUETYPE_STR);
	AstNode puts = ast_function("puts", &needs_string, vm_puts, NULL);
	AstNode call = ast_functioncall("puts", &constant_Hi);
	puts.next = &call;

	ast_render_to_console(puts);
	return 0;
}

static void vm_puts(AstNode *args) {
	puts(args->value.as_str);
}
