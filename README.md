# `rig` Toolchain
The `rig` toolchain makes C/C++ compilation possible anywhere with the best possible performance and the tiniest footprint imaginable.
The entire executable weighs less than 1 MB.

## Subcommands (WIP)
- `rig cc`: The compiler
- `rig c++`: Experimental C++ compiler. Not guaranteed to work properly.
- `rig ld`: Truly basic linker (just to conform the toolchain, prefer mold or any other)
- `rig ar`: An archiver (prefer binutils or busybox to be honest)

### Plumbing subcommands
- `rig ast`: Work with the AST
- `rig lex`: Tokenize files
