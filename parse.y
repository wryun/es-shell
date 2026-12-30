/* parse.y -- grammar for es ($Revision: 1.2 $) */

%{
/* Some yaccs insist on including stdlib.h */
#include "es.h"
#include "syntax.h"
#include "input.h"
%}

/* This seems like the wrong way to go about this? */
%code requires {
typedef struct Input Input;
typedef struct Parser Parser;
typedef struct Here Here;
}

/* older byaccs don't understand this line.
 * for them, it should work to replace it with `%pure-parser' */
%define api.pure full

%parse-param	{Parser *p}
%lex-param	{Parser *p}

%token <str>	WORD QWORD
%token		LOCAL LET FOR CLOSURE FN
%token <tree>	REDIR DUP
%token		READFROM WRITETO
%token		ANDAND BACKBACK BBFLAT BFLAT EXTRACT CALL COUNT FLAT OROR PRIM SUB
%token		NL ENDFILE ERROR
%token		MATCH

%left		'^' '='
%left		MATCH LOCAL LET FOR CLOSURE ')'
%left		ANDAND OROR NL
%left		'!'
%left <tree>	PIPE
%left		PREDIR	/* fictitious */
%right		'$'
%left		SUB

%union {
	Tree *tree;
	char *str;
	NodeKind kind;
}

%type <str>	keyword
%type <tree>	body cmd cmdsa cmdsan closure comword first fn line word param assign
		args binding bindings params nlwords words simple redir sword
		cases case
%type <kind>	binder

%start es

%%

es	: line end		{ p->tree = $1; YYACCEPT; }
	| error end		{ yyerrok; p->tree = NULL; YYABORT; }

end	: NL			{ if (!readheredocs(p, FALSE)) YYABORT; }
	| ENDFILE		{ if (!readheredocs(p, TRUE)) YYABORT; }

line	: cmd			{ $$ = $1; }
	| cmdsa line		{ $$ = mkseq("%seq", $1, $2); }

body	: cmd			{ $$ = $1; }
	| cmdsan body		{ $$ = mkseq("%seq", $1, $2); }

cmdsa	: cmd ';'		{ $$ = $1; }
	| cmd '&'		{ $$ = prefix("%background", mk(nList, thunkify($1), NULL)); }

cmdsan	: cmdsa			{ $$ = $1; }
	| cmd NL		{ $$ = $1; if (!readheredocs(p, FALSE)) YYABORT; }

cmd	:		%prec LET		{ $$ = NULL; }
	| simple				{ $$ = redirect(p, $1); if ($$ == &errornode) YYABORT; }
	| redir cmd	%prec PREDIR		{ $$ = redirect(p, mk(nRedir, $1, $2)); if ($$ == &errornode) YYABORT; }
	| first assign				{ $$ = redirect(p, mk(nAssign, $1, $2)); }
	| fn					{ $$ = redirect(p, $1); }
	| binder nl '(' bindings ')' nl cmd	{ $$ = redirect(p, mk($1, $4, $7)); }
	| cmd ANDAND nl cmd			{ $$ = mkseq("%and", $1, $4); }
	| cmd OROR nl cmd			{ $$ = mkseq("%or", $1, $4); }
 	| cmd PIPE nl cmd			{ $$ = mkpipe($1, $2->u[0].i, $2->u[1].i, $4); }
	| '!' caret cmd				{ $$ = prefix("%not", mk(nList, thunkify($3), NULL)); }
	| '~' word words			{ $$ = redirect(p, mk(nMatch, $2, $3)); }
	| EXTRACT word words			{ $$ = redirect(p, mk(nExtract, $2, $3)); }
	| MATCH word nl '(' cases ')'		{ $$ = mkmatch(p, $2, $5); }

cases	: case				{ $$ = treecons($1, NULL); }
	| cases ';' case		{ $$ = treeconsend($1, $3); }
	| cases NL case			{ $$ = treeconsend($1, $3); }

case	:				{ $$ = NULL; }
	| word first			{ $$ = mk(nMatch, $1, thunkify(redirect(p, $2))); }

simple	: first				{ $$ = treecons($1, NULL); }
	| first args			{ $$ = firstprepend($1, $2); }

args	: word				{ $$ = treecons($1, NULL); }
	| redir				{ $$ = redirappend(NULL, $1); }
	| args word			{ $$ = treeconsend($1, $2); }
	| args redir			{ $$ = redirappend($1, $2); }

redir	: DUP				{ $$ = $1; }
	| REDIR word			{ $$ = mkredir(p, $1, $2); }

bindings: binding			{ $$ = treecons($1, NULL); }
	| bindings ';' binding		{ $$ = treeconsend($1, $3); }
	| bindings NL binding		{ $$ = treeconsend($1, $3); }

binding	:				{ $$ = NULL; }
	| fn				{ $$ = $1; }
	| first assign			{ $$ = mk(nAssign, $1, $2); }

assign	: caret '=' caret words		{ $$ = $4; }

fn	: FN word params '{' body '}'	{ $$ = fnassign($2, mklambda($3, $5)); }
	| FN word			{ $$ = fnassign($2, NULL); }

first	: comword			{ $$ = $1; }
	| first '^' sword		{ $$ = mk(nConcat, $1, $3); }

sword	: comword			{ $$ = $1; }
	| keyword			{ $$ = mk(nWord, $1); }

word	: sword				{ $$ = $1; }
	| word '^' sword		{ $$ = mk(nConcat, $1, $3); }

comword	: param				{ $$ = $1; }
	| '(' nlwords ')'		{ $$ = $2; }
	| closure			{ $$ = $1; }
	| READFROM body '}'		{ $$ = mk(nDevfd, "%readfrom", thunkify($2)); }
	| WRITETO body '}'		{ $$ = mk(nDevfd, "%writeto", thunkify($2)); }
	| '$' sword			{ $$ = mk(nVar, $2); }
	| '$' sword SUB words ')'	{ $$ = mk(nVarsub, $2, $4); }
	| CALL sword			{ $$ = mk(nCall, $2); }
	| COUNT sword			{ $$ = mk(nCall, prefix("%count", treecons(mk(nVar, $2), NULL))); }
	| FLAT sword			{ $$ = flatten(mk(nVar, $2), " "); }
	| PRIM WORD			{ $$ = mk(nPrim, $2); }
	| '`' sword			{ $$ = backquote(mk(nVar, mk(nWord, "ifs")), $2); }
	| BFLAT sword			{ $$ = flatten(backquote(mk(nVar, mk(nWord, "ifs")), $2), " "); }
	| BACKBACK word	sword		{ $$ = backquote($2, $3); }
	| BBFLAT word sword		{ $$ = flatten(backquote($2, $3), " "); }

closure	: '{' body '}'					{ $$ = thunkify($2); }
	| '@' params '{' body '}'			{ $$ = mklambda($2, $4); }
	| CLOSURE nl '(' bindings ')' nl closure	{ $$ = mk(nClosure, $4, $7); }

param	: WORD				{ $$ = mk(nWord, $1); }
	| QWORD				{ $$ = mk(nQword, $1); }

params	:				{ $$ = NULL; }
	| params param			{ $$ = treeconsend($1, $2); }

words	:				{ $$ = NULL; }
	| words word			{ $$ = treeconsend($1, $2); }

nlwords :				{ $$ = NULL; }
	| nlwords word			{ $$ = treeconsend($1, $2); }
	| nlwords NL			{ $$ = $1; }

nl	:
	| nl NL

caret 	:	%prec '^'
	| '^'

binder	: LOCAL		{ $$ = nLocal; }
	| LET		{ $$ = nLet; }
	| FOR		{ $$ = nFor; }

keyword	: '!'		{ $$ = "!"; }
	| '~'		{ $$ = "~"; }
	| '='		{ $$ = "="; }
	| EXTRACT	{ $$ = "~~"; }
	| LOCAL 	{ $$ = "local"; }
	| LET		{ $$ = "let"; }
	| FOR		{ $$ = "for"; }
	| FN		{ $$ = "fn"; }
	| MATCH		{ $$ = "match"; }

