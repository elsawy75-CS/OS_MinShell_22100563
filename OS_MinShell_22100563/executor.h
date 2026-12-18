#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "ast.h"

void execute_line(CommandLine *line, int *should_exit, int *last_status);

void reap_background_children(void);

#endif
