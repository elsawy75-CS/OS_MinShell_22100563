#ifndef BUILTINS_H
#define BUILTINS_H

#include "ast.h"

int is_builtin(const char *cmd_name);

int run_builtin(const Command *cmd, int *should_exit);

#endif
