%{
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "shell.tab.h"
%}

%option noyywrap
%option nounput
%option noinput

%%

[ \t\r]+                {  }
#[^\n]*                 {  }

">>"                    { return REDIR_APPEND; }
">"                     { return REDIR_OUT; }
"<"                     { return REDIR_IN; }
"|"                     { return PIPE; }
"&"                     { return BG; }
"="                     { return ASSIGN; }
\n                      { return NEWLINE; }

[^ \t\r\n|<>&=]+        {
                            yylval.str = strdup(yytext);
                            if (!yylval.str) {
                                return 0;
                            }
                            return WORD;
                        }

%%
