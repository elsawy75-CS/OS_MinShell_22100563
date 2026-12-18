#include "ast.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_ARG_CAP 8

static char *xstrdup(const char *s) {
    char *copy = strdup(s ? s : "");
    if (!copy) {
        perror("minishell: strdup");
        exit(EXIT_FAILURE);
    }
    return copy;
}

char *expand_vars(const char *input) {
    if (!input) {
        return xstrdup("");
    }

    size_t out_cap = strlen(input) + 32;
    size_t out_len = 0;
    char *out = malloc(out_cap);
    if (!out) {
        perror("minishell: malloc");
        exit(EXIT_FAILURE);
    }

    const char *p = input;
    while (*p != '\0') {
        if (*p == '$') {
            p++;

            if (isalpha((unsigned char)*p) || *p == '_') {
                const char *start = p;
                while (isalnum((unsigned char)*p) || *p == '_') {
                    p++;
                }
                size_t name_len = (size_t)(p - start);
                char *var_name = malloc(name_len + 1);
                if (!var_name) {
                    perror("minishell: malloc");
                    exit(EXIT_FAILURE);
                }
                memcpy(var_name, start, name_len);
                var_name[name_len] = '\0';

                const char *val = getenv(var_name);
                free(var_name);

                if (val) {
                    size_t val_len = strlen(val);
                    if (out_len + val_len + 1 > out_cap) {
                        out_cap = (out_len + val_len + 1) * 2;
                        out = realloc(out, out_cap);
                        if (!out) {
                            perror("minishell: realloc");
                            exit(EXIT_FAILURE);
                        }
                    }
                    memcpy(out + out_len, val, val_len);
                    out_len += val_len;
                }
                continue;
            } else {

                if (out_len + 2 > out_cap) {
                    out_cap *= 2;
                    out = realloc(out, out_cap);
                    if (!out) {
                        perror("minishell: realloc");
                        exit(EXIT_FAILURE);
                    }
                }
                out[out_len++] = '$';
                continue;
            }
        }

        if (out_len + 2 > out_cap) {
            out_cap *= 2;
            out = realloc(out, out_cap);
            if (!out) {
                perror("minishell: realloc");
                exit(EXIT_FAILURE);
            }
        }
        out[out_len++] = *p++;
    }

    out[out_len] = '\0';
    return out;
}

Command *cmd_create(void) {
    Command *cmd = calloc(1, sizeof(Command));
    if (!cmd) {
        perror("minishell: calloc");
        exit(EXIT_FAILURE);
    }
    cmd->cap = INITIAL_ARG_CAP;
    cmd->args = calloc((size_t)cmd->cap, sizeof(char *));
    if (!cmd->args) {
        perror("minishell: calloc");
        exit(EXIT_FAILURE);
    }
    return cmd;
}

void cmd_add_arg(Command *cmd, const char *arg) {
    if (!cmd || !arg) {
        return;
    }

    if (cmd->argc + 2 > cmd->cap) {
        cmd->cap *= 2;
        cmd->args = realloc(cmd->args, (size_t)cmd->cap * sizeof(char *));
        if (!cmd->args) {
            perror("minishell: realloc");
            exit(EXIT_FAILURE);
        }
    }
    cmd->args[cmd->argc++] = expand_vars(arg);
    cmd->args[cmd->argc] = NULL;
}

void cmd_set_input(Command *cmd, const char *filename) {
    if (!cmd || !filename) {
        return;
    }
    free(cmd->input_file);
    cmd->input_file = expand_vars(filename);
}

void cmd_set_output(Command *cmd, const char *filename, int append) {
    if (!cmd || !filename) {
        return;
    }
    free(cmd->output_file);
    cmd->output_file = expand_vars(filename);
    cmd->append = append ? 1 : 0;
}

void cmd_free(Command *cmd) {
    if (!cmd) {
        return;
    }
    if (cmd->args) {
        for (int i = 0; i < cmd->argc; i++) {
            free(cmd->args[i]);
        }
        free(cmd->args);
    }
    free(cmd->input_file);
    free(cmd->output_file);
    free(cmd);
}

CommandLine *cmdline_create_empty(void) {
    CommandLine *line = calloc(1, sizeof(CommandLine));
    if (!line) {
        perror("minishell: calloc");
        exit(EXIT_FAILURE);
    }
    line->type = LINE_EMPTY;
    return line;
}

CommandLine *cmdline_create_simple(Command *cmd, int background) {
    CommandLine *line = calloc(1, sizeof(CommandLine));
    if (!line) {
        perror("minishell: calloc");
        exit(EXIT_FAILURE);
    }
    line->type = LINE_SIMPLE;
    line->cmd1 = cmd;
    line->background = background ? 1 : 0;
    return line;
}

CommandLine *cmdline_create_pipe(Command *cmd1, Command *cmd2, int background) {
    CommandLine *line = calloc(1, sizeof(CommandLine));
    if (!line) {
        perror("minishell: calloc");
        exit(EXIT_FAILURE);
    }
    line->type = LINE_PIPE;
    line->cmd1 = cmd1;
    line->cmd2 = cmd2;
    line->background = background ? 1 : 0;
    return line;
}

CommandLine *cmdline_create_assign(const char *name, const char *val) {
    CommandLine *line = calloc(1, sizeof(CommandLine));
    if (!line) {
        perror("minishell: calloc");
        exit(EXIT_FAILURE);
    }
    line->type = LINE_ASSIGN;
    line->assign_name = xstrdup(name);
    line->assign_val = expand_vars(val ? val : "");
    return line;
}

void cmdline_free(CommandLine *line) {
    if (!line) {
        return;
    }
    cmd_free(line->cmd1);
    cmd_free(line->cmd2);
    free(line->assign_name);
    free(line->assign_val);
    free(line);
}
