%{
int yylex(void);
void yyerror(const char *s);
%}

%start and_or

%token WORD
%token ASSIGNMENT_WORD

%token AND_IF
%token OR_IF

%token PIPE
%token LPAREN
%token RPAREN

%token RED_IN
%token RED_OUT
/* >> */
%token APPEND
/* << */
%token HERE_DOC

%left OR_IF
%left AND_IF
%left PIPE

%%

and_or
	:	pipe_sequence
	|	and_or	AND_IF	pipe_sequence
	|	and_or	OR_IF	pipe_sequence
	;

pipe_sequence
	:	command
	|	pipe_sequence	PIPE	command
	1;

command
	:	simple_command
	|	subshell
	|	subshell	redirect_list
	;

subshell
	:	LPAREN	and_or	RPAREN
	;

simple_command
	:	cmd_prefix	cmd_word	cmd_suffix
	|	cmd_prefix	cmd_word
	|	cmd_prefix
	|	cmd_name	cmd_suffix
	|	cmd_name
	;

cmd_prefix
	:	io_redirect
	|	ASSIGNMENT_WORD
	|	cmd_prefix	io_redirect
	|	cmd_prefix	ASSIGNMENT_WORD
	;

cmd_suffix
	:	io_redirect
	|	WORD
	|	cmd_suffix io_redirect
	|	cmd_suffix WORD
	;

cmd_word
	:	WORD
	;

cmd_name
	:	WORD
	;

redirect_list
	:	io_redirect
	|	redirect_list	io_redirect
	;

io_redirect
	:	io_file
	|	io_here
	;

io_file
	:	RED_IN	filename
	|	RED_OUT	filename
	|	APPEND	filename
	;

filename
	:	WORD
	;

io_here
	:	HERE_DOC	here_end
	;

here_end
	:	WORD
	;

%%

