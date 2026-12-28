# Contributing Guidelines

Thank you for wanting to help. To keep the codebase modular and easy to maintain, please follow the C programming style and architectural rules listed below before you submit a Pull Request.

## Table of Contents
- [1. Architecture & File Organization](#1-architecture--file-organization)
- [2. Indentation](#2-indentation)
- [3. Naming conventions](#3-naming-conventions)

---

## 1. Architecture & File Organization
We use a **"One Header, Multiple Source Files"** pattern to keep interfaces short and implementations modular.
1. **Public Headers (`.h`):** Expose a public API for each module. Keep each header file under 200 lines.
2. **Include Guards:** Use `#pragma once` at the top of each header. Avoid `#ifndef`/`#define` guards.
3. **Source Files (`.c`):** Break each module into small `.c` files.
4. **Preferred length:** Keep each source file under 100 lines.
5. **Hard limit:** Limit each `.c` file to 150 lines. Split any file that is longer.

```c
// module.h (< 200 lines)
#pragma once

typedef struct {
	int id;
	char *name;
} UserProfile;

void user_init(UserProfile *profile, const char *name);
void user_destroy(UserProfile *profile);
```

## 2. Indentation
1. **Smart Tabs:** Use tabs for indentation so each contributor can choose tab width. Use spaces for aligning text such as long function parameters or wrapped expressions.
2. **Braces:** Use **K&R style**:
3. Open function braces on a line.
4. Open control structure braces on the line.
5. Never use braces for single‑line statements.

```c
int calculate_offset(int base, int multiplier) {
	if (base < 0) return -1;
	return base * multiplier;
}
```

## 3. Naming conventions
- **Structs & Enums:** Use `typedef struct`. Typedef enum`. Name them with PascalCase.
- **Primitive Typedefs:** Use lowercase_t names, such as `stringhash_t` and `entityid_t`.
- **Functions & Variables:** Use snake_case.
- **Macros & Constants:** Use UPPER_SNAKE_CASE.

```c
typedef unsigned long long stringhash_t;
typedef uint32_t entityid_t;

typedef enum {
	STATE_IDLE,
	STATE_ACTIVE
} ConnectionState;

typedef struct {
	entityid_t id;
	stringhash_t name_hash;
	ConnectionState state;
} NetworkNode;

stringhash_t compute_string_hash(const char *str);
```
