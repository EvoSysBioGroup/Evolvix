#include "grammar_semantics.h"

/* Preamble from grammar definition. */
/* End of the preamble. */

void semantic_fun(uint32_t rule_number, token_node *p, vect_stack *stack, parsing_ctx *ctx){

  switch(rule_number){
    case 0:
    {
      // variables declaration
      token_node *p_E, *p_E1, *p_PLUS2, *p_T3;
      token_node *ttp = (token_node*) malloc(sizeof(token_node));
      ttp->token = E;
      ttp->value = NULL;
      ttp->next = NULL;
      ttp->parent = NULL;
      ttp->child = NULL;
      p_E = vect_stack_push(stack, ttp, ctx->NODE_REALLOC_SIZE);
      if (p->token == __TERM) {
        p_E1 = ctx->token_list;
        ctx->token_list = p_E;
      } else {
        p_E1 = p->next;
      }
      p->next = p_E;
      p_PLUS2 = p_E1->next;
      p_T3 = p_PLUS2->next;
      p_E1->parent = p_E;
      p_PLUS2->parent = p_E;
      p_T3->parent = p_E;
      p_E->next = p_T3->next;
      p_E->child = p_E1;
      /* Semantic action follows. */
      { }
      /* End of semantic action. */
    }
    break;
    case 1:
    {
      // variables declaration
      token_node *p_E, *p_T1;
      token_node *ttp = (token_node*) malloc(sizeof(token_node));
      ttp->token = E;
      ttp->value = NULL;
      ttp->next = NULL;
      ttp->parent = NULL;
      ttp->child = NULL;
      p_E = vect_stack_push(stack, ttp, ctx->NODE_REALLOC_SIZE);
      if (p->token == __TERM) {
        p_T1 = ctx->token_list;
        ctx->token_list = p_E;
      } else {
        p_T1 = p->next;
      }
      p->next = p_E;
      p_T1->parent = p_E;
      p_E->next = p_T1->next;
      p_E->child = p_T1;
      /* Semantic action follows. */
      { }
      /* End of semantic action. */
    }
    break;
    case 2:
    {
      // variables declaration
      token_node *p_T, *p_T1, *p_TIMES2, *p_F3;
      token_node *ttp = (token_node*) malloc(sizeof(token_node));
      ttp->token = T;
      ttp->value = NULL;
      ttp->next = NULL;
      ttp->parent = NULL;
      ttp->child = NULL;
      p_T = vect_stack_push(stack, ttp, ctx->NODE_REALLOC_SIZE);
      if (p->token == __TERM) {
        p_T1 = ctx->token_list;
        ctx->token_list = p_T;
      } else {
        p_T1 = p->next;
      }
      p->next = p_T;
      p_TIMES2 = p_T1->next;
      p_F3 = p_TIMES2->next;
      p_T1->parent = p_T;
      p_TIMES2->parent = p_T;
      p_F3->parent = p_T;
      p_T->next = p_F3->next;
      p_T->child = p_T1;
      /* Semantic action follows. */
      { }
      /* End of semantic action. */
    }
    break;
    case 3:
    {
      // variables declaration
      token_node *p_T, *p_F1;
      token_node *ttp = (token_node*) malloc(sizeof(token_node));
      ttp->token = T;
      ttp->value = NULL;
      ttp->next = NULL;
      ttp->parent = NULL;
      ttp->child = NULL;
      p_T = vect_stack_push(stack, ttp, ctx->NODE_REALLOC_SIZE);
      if (p->token == __TERM) {
        p_F1 = ctx->token_list;
        ctx->token_list = p_T;
      } else {
        p_F1 = p->next;
      }
      p->next = p_T;
      p_F1->parent = p_T;
      p_T->next = p_F1->next;
      p_T->child = p_F1;
      /* Semantic action follows. */
      { }
      /* End of semantic action. */
    }
    break;
    case 4:
    {
      // variables declaration
      token_node *p_F, *p_LPAR1, *p_E2, *p_RPAR3;
      token_node *ttp = (token_node*) malloc(sizeof(token_node));
      ttp->token = F;
      ttp->value = NULL;
      ttp->next = NULL;
      ttp->parent = NULL;
      ttp->child = NULL;
      p_F = vect_stack_push(stack, ttp, ctx->NODE_REALLOC_SIZE);
      if (p->token == __TERM) {
        p_LPAR1 = ctx->token_list;
        ctx->token_list = p_F;
      } else {
        p_LPAR1 = p->next;
      }
      p->next = p_F;
      p_E2 = p_LPAR1->next;
      p_RPAR3 = p_E2->next;
      p_LPAR1->parent = p_F;
      p_E2->parent = p_F;
      p_RPAR3->parent = p_F;
      p_F->next = p_RPAR3->next;
      p_F->child = p_LPAR1;
      /* Semantic action follows. */
      { }
      /* End of semantic action. */
    }
    break;
    case 5:
    {
      // variables declaration
      token_node *p_F, *p_NUMBER1;
      token_node *ttp = (token_node*) malloc(sizeof(token_node));
      ttp->token = F;
      ttp->value = NULL;
      ttp->next = NULL;
      ttp->parent = NULL;
      ttp->child = NULL;
      p_F = vect_stack_push(stack, ttp, ctx->NODE_REALLOC_SIZE);
      if (p->token == __TERM) {
        p_NUMBER1 = ctx->token_list;
        ctx->token_list = p_F;
      } else {
        p_NUMBER1 = p->next;
      }
      p->next = p_F;
      p_NUMBER1->parent = p_F;
      p_F->next = p_NUMBER1->next;
      p_F->child = p_NUMBER1;
      /* Semantic action follows. */
      { }
      /* End of semantic action. */
    }
    break;
  }
}