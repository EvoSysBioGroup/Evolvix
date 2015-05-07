#include "grammar.h"

const gr_token __gr_token_alloc[] = {E, T, F, PLUS, TIMES, LPAR, RPAR, NUMBER, __TERM};

const char * const __gr_token_name[] = {"E", "T", "F", "PLUS", "TIMES", "LPAR", "RPAR", "NUMBER", "__TERM"};

const gr_rule __grammar[] = {
  {0, E, 3, (gr_token []){E, PLUS, T}},
  {1, E, 1, (gr_token []){T}},
  {2, T, 3, (gr_token []){T, TIMES, F}},
  {3, T, 1, (gr_token []){F}},
  {4, F, 3, (gr_token []){LPAR, E, RPAR}},
  {5, F, 1, (gr_token []){NUMBER}}
};
void init_grammar(parsing_ctx *ctx)
{
  ctx->gr_token_alloc = __gr_token_alloc;
  ctx->gr_token_name = __gr_token_name;
  ctx->grammar = __grammar;
}
const char * gr_token_to_string(gr_token token){
  if (token < __NTERM_LEN)
    return __gr_token_name[token]; //token is a nonterminal
  else if (is_terminal(token))
    return __gr_token_name[token_value(token)];  //token is a terminal
  else {
  fprintf(stdout, "ERROR> gr_token_to_string received a malformed input token: %d\n", token);
    exit(1);
  }
}