#ifndef AST_H
#define AST_H

typedef struct Command {
    char **args;
    int argc;
    int cap;
    char *input_file;
    char *output_file;
    int append;
} Command;

typedef enum LineType {
    LINE_EMPTY = 0,
    LINE_SIMPLE,
    LINE_PIPE,
    LINE_ASSIGN
} LineType;

typedef struct CommandLine {
    LineType type;
    Command *cmd1;
    Command *cmd2;
    char *assign_name;
    char *assign_val;
    int background;
} CommandLine;

Command *cmd_create(void);
void cmd_add_arg(Command *cmd, const char *arg);
void cmd_set_input(Command *cmd, const char *filename);
void cmd_set_output(Command *cmd, const char *filename, int append);
void cmd_free(Command *cmd);

CommandLine *cmdline_create_empty(void);
CommandLine *cmdline_create_simple(Command *cmd, int background);
CommandLine *cmdline_create_pipe(Command *cmd1, Command *cmd2, int background);
CommandLine *cmdline_create_assign(const char *name, const char *val);
void cmdline_free(CommandLine *line);

char *expand_vars(const char *input);

#endif
