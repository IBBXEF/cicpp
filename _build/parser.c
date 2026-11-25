#pragma once
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
struct anyptr;
struct clist_anyptr;
void clist_anyptr_free(clist_anyptr l);
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
struct binop;
struct unop;
struct token;
#include <stdlib.h>
#include <stdio.h>
struct clist_voidptr;
struct string_list;
#include <string.h>
int string_list_find(string_list l, const char* str);
struct toklist;
void pop_token_stack(int* cou, toklist* l, char* stack, int line, int column, const char* file);
struct lexing_state;
void lexing_step(int* cou, toklist* ret, char c, char* last_buffer, lexing_state* state, int line, int column, const char* file);
toklist lex_string(const char* str);
toklist lex_file(const char* path);
#include <stdlib.h>
#include <stdio.h>
struct parsing_typlist;
struct parsing_exprlist;
struct parsing_instrlist;
struct parsing_decllist;
struct match_branches_list;
struct type_constr_list;
struct parsing_typ;
struct parsing_expr;
struct type_constr;
struct parsing_decl;
struct match_branch;
struct parsing_instr;
struct parsing_ast;
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
void print_ident(FILE* fptr);
void add_ident(int i);
char* new_unique_name();
struct strstrmap;
struct c_typlist;
struct switch_branch_list;
struct c_decllist;
struct c_instrlist;
struct c_exprlist;
struct c_typ;
struct c_expr;
struct c_decl;
struct switch_branch;
struct c_instr;
void print_c_instr_to_file(FILE* fptr, c_instr* ist);
struct c_ast;
c_typ parsing_typ_to_c_typ(parsing_typ t, strstrmap* env);
void parsing_instr_to_c_instr(parsing_instr ist, c_instrlist* outs, strstrmap* env);
c_expr parsing_expr_to_c_expr(parsing_expr e, c_instrlist* outs, strstrmap* env);
void parsing_decl_to_c_decl(parsing_decl t, c_decllist* outdecls, strstrmap* env);
c_ast parsing_ast_to_c_ast(parsing_ast t);
#include <limits.h>
#include <stdio.h>
#include <string.h>
int string_list_thingy(string_list* l, char* str);
char* copy_string_until_char(const char** str, char c);
struct gram_rule_t;
gram_rule_t* make_rule(const char* str, void* (*rule_result_function)(clist_voidptr), string_list* nonterm_symbs);
struct anyptr {
  void* ptr;
  void (*free_func)(void*);
  int* n_refs;
  static
  void do_nothing(void* p){
    p = p;
  }
  void init(void* _ptr, void (*_free_func)(void*)){
    ptr = _ptr;
    free_func = _free_func;
    n_refs = (int*)malloc(4);
    *(n_refs) = 1;
  }
  void init_view(void* _ptr){
    ptr = _ptr;
    free_func = do_nothing;
    n_refs = (int*)malloc(4);
    *(n_refs) = INT_MAX;
  }
  anyptr get_view(){
    anyptr ret;
    (ret).init_view(ptr);
    return ret;
  }
  anyptr get_copy(){
    anyptr ret = *(this);
    if ((*(n_refs)) < (INT_MAX)) {
      *(n_refs) = (*(n_refs)) + (1);
    }
    return ret;
  }
  void init_null(){
    init_view(nullptr);
  }
  void* get(){
    return ptr;
  }
  void del(){
    *(n_refs) = (*(n_refs)) - (1);
    if (!(*(n_refs))) {
      free_func(ptr);
      free(n_refs);
      ptr = nullptr;
    } else
    if ((*(n_refs)) < (0)) {
      printf("error: a freed shared pointer has been dereferenced\n");
      exit(-(1));
    }
  }
};
#define dat_t anyptr
#define clist clist_anyptr
struct clist {
  struct _clist {
    dat_t dat;
    _clist* next;
  };
  _clist* l;
  void push(dat_t dat){
    _clist* n = (_clist*)malloc(sizeof(_clist));
    (n)->dat = dat;
    (n)->next = l;
    l = n;
  }
  dat_t pop(){
    dat_t ret = (l)->dat;
    _clist* tmp = (l)->next;
    free(l);
    l = tmp;
    return ret;
  }
  void del(){
    while (l) {
      pop();
    }
  }
  int len(){
    int ret = 0;
    _clist* t;
    t = l;
    while (t) {
      ret = (ret) + (1);
      t = (t)->next;
    }
    return ret;
  }
  dat_t* ith_ref(int ind){
    _clist* t = l;
    int i = ind;
    while ((i) > (0)) {
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      t = (t)->next;
      i = (i) - (1);
    }
    if (!(t)) {
      printf("out of range in list: index %d while len is %d\n", ind, len());
      exit(-(1));
    }
    dat_t* ret = &((t)->dat);
    return ret;
  }
  dat_t ith(int i){
    return *(ith_ref(i));
  }
  void reverse(){
    clist rev;
    (rev).init();
    while (l) {
      (rev).push(pop());
    }
    l = (rev).l;
  }
  clist deepcopy(){
    clist ret;
    (ret).init();
    int i = 0;
    while ((i) < (len())) {
      (ret).push(ith(((len()) - (i)) - (1)));
      i = (i) + (1);
    }
    return ret;
  }
  clist tail(){
    clist ret;
    (ret).l = (l)->next;
    return ret;
  }
  void append(dat_t dat){
    if ((l) == (nullptr)) {
      push(dat);
    } else {
      clist tmp = tail();
      (tmp).append(dat);
      (l)->next = (tmp).l;
    }
  }
  void fuse(clist other){
    if ((l) == (nullptr)) {
      l = (other).l;
    } else {
      clist tmp = tail();
      (tmp).fuse(other);
      (l)->next = (tmp).l;
    }
  }
  dat_t remove(int i){
    if ((i) == (0)) {
      return pop();
    } else {
      clist tmp = tail();
      dat_t ret = (tmp).remove((i) - (1));
      (l)->next = (tmp).l;
      return ret;
    }
  }
  void init(){
    l = nullptr;
  }
};
#undef dat_t
#undef clist
void clist_anyptr_free(clist_anyptr l){
  while ((l).len()) {
    ((l).pop()).del();
  }
}
struct binop {
  enum { Add, Mul, Sub, Div, Band, Bor, Land, Lor, Eq, Leq, Lt, Neq, Geq, Gt } kind;
  void fprint(FILE* fptr){
    if ((kind) == (Eq)) {
      fprintf(fptr, "==");
    } else
    if ((kind) == (Neq)) {
      fprintf(fptr, "!=");
    } else
    if ((kind) == (Lt)) {
      fprintf(fptr, "<");
    } else
    if ((kind) == (Leq)) {
      fprintf(fptr, "<=");
    } else
    if ((kind) == (Land)) {
      fprintf(fptr, "&&");
    } else
    if ((kind) == (Lor)) {
      fprintf(fptr, "||");
    } else
    if ((kind) == (Band)) {
      fprintf(fptr, "&");
    } else
    if ((kind) == (Bor)) {
      fprintf(fptr, "|");
    } else
    if ((kind) == (Gt)) {
      fprintf(fptr, ">");
    } else
    if ((kind) == (Geq)) {
      fprintf(fptr, ">=");
    } else
    if ((kind) == (Div)) {
      fprintf(fptr, "/");
    } else
    if ((kind) == (Mul)) {
      fprintf(fptr, "*");
    } else
    if ((kind) == (Sub)) {
      fprintf(fptr, "-");
    } else
    if ((kind) == (Add)) {
      fprintf(fptr, "+");
    }
  }
  void print(){
    fprint(stdout);
  }
};
struct unop {
  enum { Lnot, Neg, Addr, Deref } kind;
  void fprint(FILE* fptr){
    if ((kind) == (Lnot)) {
      fprintf(fptr, "!");
    } else
    if ((kind) == (Neg)) {
      fprintf(fptr, "-");
    } else
    if ((kind) == (Addr)) {
      fprintf(fptr, "&");
    } else
    if ((kind) == (Deref)) {
      fprintf(fptr, "*");
    }
  }
  void print(){
    fprint(stdout);
  }
};
struct token {
  enum { TVoid, TInt, TChar, TBool, If, Elif, Else, Return, While, Match, With, Const, Typeof, As, Type, Fun, Static, Specialize, Include, Include_C, LPAREN, RPAREN, LSQUAR, RSQUAR, LBRACK, RBRACK, Binop, Unop, Comma, Semicol, Set, Colon, TwoColon, Hashtag, Dot, Arrow, Implies, VInt, VString, Ident, EndOfInput } kind;
  union {
    struct {
      binop op;
    } Binop_dat;
    struct {
      unop op;
    } Unop_dat;
    struct {
      int i;
    } VInt_dat;
    struct {
      const char* str;
    } VString_dat;
    struct {
      const char* str;
    } Ident_dat;
   } dat;
  int line;
  int column;
  const char* file;
  void init_EOI(){
    kind = EndOfInput;
  }
  bool eq(token b){
    if ((kind) != ((b).kind)) {
      return false;
    }
    auto _unique_0 = *(this);
    switch (_unique_0.kind) {
    case token::Binop : {
      auto op = _unique_0.dat.Binop_dat.op;
      return ((op).kind) == (((((b).dat).Binop_dat).op).kind);
      break;}
    case token::Unop : {
      auto op = _unique_0.dat.Unop_dat.op;
      return ((op).kind) == (((((b).dat).Unop_dat).op).kind);
      break;}
    case token::VInt : {
      auto i = _unique_0.dat.VInt_dat.i;
      return (i) == ((((b).dat).VInt_dat).i);
      break;}
    case token::VString : {
      auto str = _unique_0.dat.VString_dat.str;
      return !(strcmp(str, (((b).dat).VString_dat).str));
      break;}
    case token::Ident : {
      auto str = _unique_0.dat.Ident_dat.str;
      return !(strcmp(str, (((b).dat).Ident_dat).str));
      break;}
    default: {
      return true;
      break;}
    }
  }
  void print(){
    auto _unique_1 = *(this);
    switch (_unique_1.kind) {
    case token::LPAREN : {
      printf("(");
      break;}
    case token::RPAREN : {
      printf(")");
      break;}
    case token::LSQUAR : {
      printf("[");
      break;}
    case token::RSQUAR : {
      printf("]");
      break;}
    case token::LBRACK : {
      printf("{");
      break;}
    case token::RBRACK : {
      printf("}");
      break;}
    case token::TInt : {
      printf("int");
      break;}
    case token::TVoid : {
      printf("void");
      break;}
    case token::TChar : {
      printf("char");
      break;}
    case token::TBool : {
      printf("bool");
      break;}
    case token::Const : {
      printf("const");
      break;}
    case token::Static : {
      printf("static");
      break;}
    case token::Fun : {
      printf("fun");
      break;}
    case token::As : {
      printf("as");
      break;}
    case token::Specialize : {
      printf("specialize");
      break;}
    case token::Type : {
      printf("type");
      break;}
    case token::While : {
      printf("while");
      break;}
    case token::If : {
      printf("if");
      break;}
    case token::Else : {
      printf("else");
      break;}
    case token::Elif : {
      printf("elif");
      break;}
    case token::Match : {
      printf("match");
      break;}
    case token::With : {
      printf("match");
      break;}
    case token::Return : {
      printf("return");
      break;}
    case token::Hashtag : {
      printf("#");
      break;}
    case token::Set : {
      printf("=");
      break;}
    case token::Dot : {
      printf(".");
      break;}
    case token::Arrow : {
      printf("->");
      break;}
    case token::Implies : {
      printf("=>");
      break;}
    case token::Comma : {
      printf(",");
      break;}
    case token::Semicol : {
      printf(";");
      break;}
    case token::Ident : {
      auto str = _unique_1.dat.Ident_dat.str;
      printf("%s", str);
      break;}
    case token::VInt : {
      auto i = _unique_1.dat.VInt_dat.i;
      printf("%d", i);
      break;}
    case token::VString : {
      auto str = _unique_1.dat.VString_dat.str;
      printf("\"%s\"", str);
      break;}
    case token::Binop : {
      auto op = _unique_1.dat.Binop_dat.op;
      (op).print();
      break;}
    case token::Unop : {
      auto op = _unique_1.dat.Unop_dat.op;
      (op).print();
      break;}
    case token::Typeof : {
      printf("typeof");
      break;}
    case token::EndOfInput : {
      printf("<EndOfInput>");
      break;}
    default: {
      printf("kind:%d", (int)kind);
      break;}
    }
  }
};
#define dat_t void*
#define clist clist_voidptr
struct clist {
  struct _clist {
    dat_t dat;
    _clist* next;
  };
  _clist* l;
  void push(dat_t dat){
    _clist* n = (_clist*)malloc(sizeof(_clist));
    (n)->dat = dat;
    (n)->next = l;
    l = n;
  }
  dat_t pop(){
    dat_t ret = (l)->dat;
    _clist* tmp = (l)->next;
    free(l);
    l = tmp;
    return ret;
  }
  void del(){
    while (l) {
      pop();
    }
  }
  int len(){
    int ret = 0;
    _clist* t;
    t = l;
    while (t) {
      ret = (ret) + (1);
      t = (t)->next;
    }
    return ret;
  }
  dat_t* ith_ref(int ind){
    _clist* t = l;
    int i = ind;
    while ((i) > (0)) {
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      t = (t)->next;
      i = (i) - (1);
    }
    if (!(t)) {
      printf("out of range in list: index %d while len is %d\n", ind, len());
      exit(-(1));
    }
    dat_t* ret = &((t)->dat);
    return ret;
  }
  dat_t ith(int i){
    return *(ith_ref(i));
  }
  void reverse(){
    clist rev;
    (rev).init();
    while (l) {
      (rev).push(pop());
    }
    l = (rev).l;
  }
  clist deepcopy(){
    clist ret;
    (ret).init();
    int i = 0;
    while ((i) < (len())) {
      (ret).push(ith(((len()) - (i)) - (1)));
      i = (i) + (1);
    }
    return ret;
  }
  clist tail(){
    clist ret;
    (ret).l = (l)->next;
    return ret;
  }
  void append(dat_t dat){
    if ((l) == (nullptr)) {
      push(dat);
    } else {
      clist tmp = tail();
      (tmp).append(dat);
      (l)->next = (tmp).l;
    }
  }
  void fuse(clist other){
    if ((l) == (nullptr)) {
      l = (other).l;
    } else {
      clist tmp = tail();
      (tmp).fuse(other);
      (l)->next = (tmp).l;
    }
  }
  dat_t remove(int i){
    if ((i) == (0)) {
      return pop();
    } else {
      clist tmp = tail();
      dat_t ret = (tmp).remove((i) - (1));
      (l)->next = (tmp).l;
      return ret;
    }
  }
  void init(){
    l = nullptr;
  }
};
#undef dat_t
#undef clist
#define dat_t const char*
#define clist string_list
struct clist {
  struct _clist {
    dat_t dat;
    _clist* next;
  };
  _clist* l;
  void push(dat_t dat){
    _clist* n = (_clist*)malloc(sizeof(_clist));
    (n)->dat = dat;
    (n)->next = l;
    l = n;
  }
  dat_t pop(){
    dat_t ret = (l)->dat;
    _clist* tmp = (l)->next;
    free(l);
    l = tmp;
    return ret;
  }
  void del(){
    while (l) {
      pop();
    }
  }
  int len(){
    int ret = 0;
    _clist* t;
    t = l;
    while (t) {
      ret = (ret) + (1);
      t = (t)->next;
    }
    return ret;
  }
  dat_t* ith_ref(int ind){
    _clist* t = l;
    int i = ind;
    while ((i) > (0)) {
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      t = (t)->next;
      i = (i) - (1);
    }
    if (!(t)) {
      printf("out of range in list: index %d while len is %d\n", ind, len());
      exit(-(1));
    }
    dat_t* ret = &((t)->dat);
    return ret;
  }
  dat_t ith(int i){
    return *(ith_ref(i));
  }
  void reverse(){
    clist rev;
    (rev).init();
    while (l) {
      (rev).push(pop());
    }
    l = (rev).l;
  }
  clist deepcopy(){
    clist ret;
    (ret).init();
    int i = 0;
    while ((i) < (len())) {
      (ret).push(ith(((len()) - (i)) - (1)));
      i = (i) + (1);
    }
    return ret;
  }
  clist tail(){
    clist ret;
    (ret).l = (l)->next;
    return ret;
  }
  void append(dat_t dat){
    if ((l) == (nullptr)) {
      push(dat);
    } else {
      clist tmp = tail();
      (tmp).append(dat);
      (l)->next = (tmp).l;
    }
  }
  void fuse(clist other){
    if ((l) == (nullptr)) {
      l = (other).l;
    } else {
      clist tmp = tail();
      (tmp).fuse(other);
      (l)->next = (tmp).l;
    }
  }
  dat_t remove(int i){
    if ((i) == (0)) {
      return pop();
    } else {
      clist tmp = tail();
      dat_t ret = (tmp).remove((i) - (1));
      (l)->next = (tmp).l;
      return ret;
    }
  }
  void init(){
    l = nullptr;
  }
};
#undef dat_t
#undef clist
int string_list_find(string_list l, const char* str){
  int i = 0;
  while ((i) < ((l).len())) {
    if (!(strcmp((l).ith(i), str))) {
      return i;
    }
    i = (i) + (1);
  }
  return -(1);
}
#define dat_t token
#define clist toklist
struct clist {
  struct _clist {
    dat_t dat;
    _clist* next;
  };
  _clist* l;
  void push(dat_t dat){
    _clist* n = (_clist*)malloc(sizeof(_clist));
    (n)->dat = dat;
    (n)->next = l;
    l = n;
  }
  dat_t pop(){
    dat_t ret = (l)->dat;
    _clist* tmp = (l)->next;
    free(l);
    l = tmp;
    return ret;
  }
  void del(){
    while (l) {
      pop();
    }
  }
  int len(){
    int ret = 0;
    _clist* t;
    t = l;
    while (t) {
      ret = (ret) + (1);
      t = (t)->next;
    }
    return ret;
  }
  dat_t* ith_ref(int ind){
    _clist* t = l;
    int i = ind;
    while ((i) > (0)) {
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      t = (t)->next;
      i = (i) - (1);
    }
    if (!(t)) {
      printf("out of range in list: index %d while len is %d\n", ind, len());
      exit(-(1));
    }
    dat_t* ret = &((t)->dat);
    return ret;
  }
  dat_t ith(int i){
    return *(ith_ref(i));
  }
  void reverse(){
    clist rev;
    (rev).init();
    while (l) {
      (rev).push(pop());
    }
    l = (rev).l;
  }
  clist deepcopy(){
    clist ret;
    (ret).init();
    int i = 0;
    while ((i) < (len())) {
      (ret).push(ith(((len()) - (i)) - (1)));
      i = (i) + (1);
    }
    return ret;
  }
  clist tail(){
    clist ret;
    (ret).l = (l)->next;
    return ret;
  }
  void append(dat_t dat){
    if ((l) == (nullptr)) {
      push(dat);
    } else {
      clist tmp = tail();
      (tmp).append(dat);
      (l)->next = (tmp).l;
    }
  }
  void fuse(clist other){
    if ((l) == (nullptr)) {
      l = (other).l;
    } else {
      clist tmp = tail();
      (tmp).fuse(other);
      (l)->next = (tmp).l;
    }
  }
  dat_t remove(int i){
    if ((i) == (0)) {
      return pop();
    } else {
      clist tmp = tail();
      dat_t ret = (tmp).remove((i) - (1));
      (l)->next = (tmp).l;
      return ret;
    }
  }
  void init(){
    l = nullptr;
  }
};
#undef dat_t
#undef clist
void pop_token_stack(int* cou, toklist* l, char* stack, int line, int column, const char* file){
  if (!(*(cou))) {
    return;
  }
  stack[*(cou)] = 0;
  token tok;
  if ((!(strncmp("void", stack, *(cou)))) && ((*(cou)) == (4))) {
    tok = (token){.kind=token::TVoid};
  } else
  if ((!(strncmp("int", stack, *(cou)))) && ((*(cou)) == (3))) {
    tok = (token){.kind=token::TInt};
  } else
  if ((!(strncmp("char", stack, *(cou)))) && ((*(cou)) == (4))) {
    tok = (token){.kind=token::TChar};
  } else
  if ((!(strncmp("bool", stack, *(cou)))) && ((*(cou)) == (4))) {
    tok = (token){.kind=token::TBool};
  } else
  if ((!(strncmp("if", stack, *(cou)))) && ((*(cou)) == (2))) {
    tok = (token){.kind=token::If};
  } else
  if ((!(strncmp("elif", stack, *(cou)))) && ((*(cou)) == (4))) {
    tok = (token){.kind=token::Elif};
  } else
  if ((!(strncmp("else", stack, *(cou)))) && ((*(cou)) == (4))) {
    tok = (token){.kind=token::Else};
  } else
  if ((!(strncmp("return", stack, *(cou)))) && ((*(cou)) == (6))) {
    tok = (token){.kind=token::Return};
  } else
  if ((!(strncmp("while", stack, *(cou)))) && ((*(cou)) == (5))) {
    tok = (token){.kind=token::While};
  } else
  if ((!(strncmp("match", stack, *(cou)))) && ((*(cou)) == (5))) {
    tok = (token){.kind=token::Match};
  } else
  if ((!(strncmp("with", stack, *(cou)))) && ((*(cou)) == (4))) {
    tok = (token){.kind=token::With};
  } else
  if ((!(strncmp("type", stack, *(cou)))) && ((*(cou)) == (4))) {
    tok = (token){.kind=token::Type};
  } else
  if ((!(strncmp("fun", stack, *(cou)))) && ((*(cou)) == (3))) {
    tok = (token){.kind=token::Fun};
  } else
  if ((!(strncmp("static", stack, *(cou)))) && ((*(cou)) == (6))) {
    tok = (token){.kind=token::Static};
  } else
  if ((!(strncmp("specialize", stack, *(cou)))) && ((*(cou)) == (10))) {
    tok = (token){.kind=token::Specialize};
  } else
  if ((!(strncmp("typeof", stack, *(cou)))) && ((*(cou)) == (6))) {
    tok = (token){.kind=token::Typeof};
  } else
  if ((!(strncmp("const", stack, *(cou)))) && ((*(cou)) == (5))) {
    tok = (token){.kind=token::Const};
  } else
  if ((!(strncmp("as", stack, *(cou)))) && ((*(cou)) == (2))) {
    tok = (token){.kind=token::As};
  } else
  if ((!(strncmp("include", stack, *(cou)))) && ((*(cou)) == (7))) {
    tok = (token){.kind=token::Include};
  } else
  if ((!(strncmp("include_C", stack, *(cou)))) && ((*(cou)) == (9))) {
    tok = (token){.kind=token::Include_C};
  } else
  if ((!(strncmp("include_c", stack, *(cou)))) && ((*(cou)) == (9))) {
    tok = (token){.kind=token::Include_C};
  } else
  if (((*(stack)) >= (48)) && ((*(stack)) <= (57))) {
    char* end;
    int i = strtol(stack, &(end), 10);
    if ((end) != ((stack) + (*(cou)))) {
      printf("invalid integer: %s\n", stack);
      exit(-(1));
    }
    tok = (token){.kind=token::VInt, .dat={.VInt_dat={.i=i}}};
  } else {
    char* str = (char*)malloc((*(cou)) + (1));
    strncpy(str, stack, *(cou));
    str[*(cou)] = 0;
    tok = (token){.kind=token::Ident, .dat={.Ident_dat={.str=str}}};
  }
  (tok).line = line;
  (tok).column = column;
  (tok).file = file;
  (l)->append(tok);
  *(cou) = 0;
}
struct lexing_state {
  enum { LEXING_IDENT_OR_INT, LEXING_STRING, LEXING_STRING_SPECIAL, LINE_COMMENT, LEXING_CHAR, LEXING_CHAR_SPECIAL } kind;
};
void lexing_step(int* cou, toklist* ret, char c, char* last_buffer, lexing_state* state, int line, int column, const char* file){
  auto _unique_2 = *(state);
  switch (_unique_2.kind) {
  case lexing_state::LEXING_STRING : {
    last_buffer[*(cou)] = c;
    *(cou) = (*(cou)) + (1);
    if ((c) == (92)) {
      *(state) = (lexing_state){.kind=lexing_state::LEXING_STRING_SPECIAL};
    } else
    if ((c) == (34)) {
      char* str = (char*)malloc(*(cou));
      strncpy(str, last_buffer, (*(cou)) - (1));
      str[(*(cou)) - (1)] = 0;
      token tok = (token){.kind=token::VString, .dat={.VString_dat={.str=str}}};
      (ret)->append(tok);
      *(cou) = 0;
      *(state) = (lexing_state){.kind=lexing_state::LEXING_IDENT_OR_INT};
    }
    return;
   break;}
  case lexing_state::LEXING_STRING_SPECIAL : {
    last_buffer[*(cou)] = c;
    *(cou) = (*(cou)) + (1);
    *(state) = (lexing_state){.kind=lexing_state::LEXING_STRING};
    return;
   break;}
  case lexing_state::LINE_COMMENT : {
    if ((c) == (10)) {
      *(state) = (lexing_state){.kind=lexing_state::LEXING_IDENT_OR_INT};
    }
    return;
   break;}
  case lexing_state::LEXING_CHAR : {
    if ((c) == (92)) {
      *(cou) = 0;
      *(state) = (lexing_state){.kind=lexing_state::LEXING_CHAR_SPECIAL};
    } else
    if ((*(cou)) == (1)) {
      if ((c) != (39)) {
        printf("immediate character value must be exactly one character long: found %c instead of '\n", c);
        exit(-(1));
      }
      int i = last_buffer[0];
      token tok = (token){.kind=token::VInt, .dat={.VInt_dat={.i=i}}};
      (ret)->append(tok);
      *(cou) = 0;
      *(state) = (lexing_state){.kind=lexing_state::LEXING_IDENT_OR_INT};
    } else {
      last_buffer[*(cou)] = c;
      *(cou) = (*(cou)) + (1);
    }
    return;
   break;}
  case lexing_state::LEXING_CHAR_SPECIAL : {
    if ((*(cou)) == (1)) {
      if ((c) != (39)) {
        printf("special immediate character value must be exactly one character long: found %c instead of '\n", c);
        exit(-(1));
      }
      int i;
      if ((last_buffer[0]) == (110)) {
        i = 10;
      } else
      if ((last_buffer[0]) == (116)) {
        i = 9;
      } else
      if ((last_buffer[0]) == (48)) {
        i = 0;
      } else
      i = last_buffer[0];
      token tok = (token){.kind=token::VInt, .dat={.VInt_dat={.i=i}}};
      (ret)->append(tok);
      *(cou) = 0;
      *(state) = (lexing_state){.kind=lexing_state::LEXING_IDENT_OR_INT};
    } else {
      last_buffer[*(cou)] = c;
      *(cou) = (*(cou)) + (1);
    }
    return;
   break;}
  default: {
   break;}
  }
  token* n;
  if ((((c) == (32)) || ((c) == (10))) || ((c) == (9))) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
  } else
  if ((((((c) >= (48)) && ((c) <= (57))) || (((c) >= (97)) && ((c) <= (122)))) || (((c) >= (65)) && ((c) <= (90)))) || ((c) == (95))) {
    last_buffer[*(cou)] = c;
    *(cou) = (*(cou)) + (1);
  } else
  if ((c) == (59)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    (ret)->append((token){.kind=token::Semicol});
  } else
  if ((c) == (44)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    (ret)->append((token){.kind=token::Comma});
  } else
  if ((c) == (46)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    (ret)->append((token){.kind=token::Dot});
  } else
  if ((c) == (35)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    (ret)->append((token){.kind=token::Hashtag});
  } else
  if ((c) == (60)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    binop op = (binop){.kind=binop::Lt};
    (ret)->append((token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}});
  } else
  if ((c) == (62)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    n = (ret)->ith_ref(((ret)->len()) - (1));
    auto _unique_3 = *(n);
    switch (_unique_3.kind) {
    case token::Binop : {
      auto op = _unique_3.dat.Binop_dat.op;
      auto _unique_4 = op;
      switch (_unique_4.kind) {
      case binop::Sub : {
        *(n) = (token){.kind=token::Arrow};
         break;}
      default: {
        binop op = (binop){.kind=binop::Gt};
        (ret)->append((token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}});
         break;}
      }
      break;}
    case token::Set : {
      *(n) = (token){.kind=token::Implies};
      break;}
    default: {
      binop op = (binop){.kind=binop::Gt};
      (ret)->append((token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}});
      break;}
    }
  } else
  if ((c) == (40)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    (ret)->append((token){.kind=token::LPAREN});
  } else
  if ((c) == (41)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    (ret)->append((token){.kind=token::RPAREN});
  } else
  if ((c) == (91)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    (ret)->append((token){.kind=token::LSQUAR});
  } else
  if ((c) == (93)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    (ret)->append((token){.kind=token::RSQUAR});
  } else
  if ((c) == (123)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    (ret)->append((token){.kind=token::LBRACK});
  } else
  if ((c) == (125)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    (ret)->append((token){.kind=token::RBRACK});
  } else
  if ((c) == (61)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    n = (ret)->ith_ref(((ret)->len()) - (1));
    auto _unique_5 = *(n);
    switch (_unique_5.kind) {
    case token::Set : {
      binop op = (binop){.kind=binop::Eq};
      *(n) = (token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}};
      break;}
    case token::Unop : {
      auto op = _unique_5.dat.Unop_dat.op;
      auto _unique_6 = op;
      switch (_unique_6.kind) {
      case unop::Lnot : {
        binop op = (binop){.kind=binop::Neq};
        *(n) = (token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}};
         break;}
      default: {
        (ret)->append((token){.kind=token::Set});
         break;}
      }
      break;}
    case token::Binop : {
      auto op = _unique_5.dat.Binop_dat.op;
      auto _unique_7 = op;
      switch (_unique_7.kind) {
      case binop::Lt : {
        binop op = (binop){.kind=binop::Leq};
        *(n) = (token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}};
         break;}
      case binop::Gt : {
        binop op = (binop){.kind=binop::Geq};
        *(n) = (token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}};
         break;}
      default: {
        (ret)->append((token){.kind=token::Set});
         break;}
      }
      break;}
    default: {
      (ret)->append((token){.kind=token::Set});
      break;}
    }
  } else
  if ((c) == (58)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    n = (ret)->ith_ref(((ret)->len()) - (1));
    auto _unique_8 = *(n);
    switch (_unique_8.kind) {
    case token::Colon : {
      *(n) = (token){.kind=token::TwoColon};
      break;}
    default: {
      (ret)->append((token){.kind=token::Colon});
      break;}
    }
  } else
  if ((c) == (38)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    n = (ret)->ith_ref(((ret)->len()) - (1));
    auto _unique_9 = *(n);
    switch (_unique_9.kind) {
    case token::Binop : {
      auto op = _unique_9.dat.Binop_dat.op;
      auto _unique_10 = op;
      switch (_unique_10.kind) {
      case binop::Band : {
        binop op = (binop){.kind=binop::Land};
        *(n) = (token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}};
         break;}
      default: {
        binop op = (binop){.kind=binop::Band};
        (ret)->append((token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}});
         break;}
      }
      break;}
    default: {
      binop op = (binop){.kind=binop::Band};
      (ret)->append((token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}});
      break;}
    }
  } else
  if ((c) == (124)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    n = (ret)->ith_ref(((ret)->len()) - (1));
    auto _unique_11 = *(n);
    switch (_unique_11.kind) {
    case token::Binop : {
      auto op = _unique_11.dat.Binop_dat.op;
      auto _unique_12 = op;
      switch (_unique_12.kind) {
      case binop::Bor : {
        binop op = (binop){.kind=binop::Lor};
        *(n) = (token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}};
         break;}
      default: {
        binop op = (binop){.kind=binop::Bor};
        (ret)->append((token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}});
         break;}
      }
      break;}
    default: {
      binop op = (binop){.kind=binop::Bor};
      (ret)->append((token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}});
      break;}
    }
  } else
  if ((c) == (33)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    unop op = (unop){.kind=unop::Lnot};
    (ret)->append((token){.kind=token::Unop, .dat={.Unop_dat={.op=op}}});
  } else
  if ((c) == (43)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    binop op = (binop){.kind=binop::Add};
    (ret)->append((token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}});
  } else
  if ((c) == (45)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    binop op = (binop){.kind=binop::Sub};
    (ret)->append((token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}});
  } else
  if ((c) == (42)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    binop op = (binop){.kind=binop::Mul};
    (ret)->append((token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}});
  } else
  if ((c) == (47)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    n = (ret)->ith_ref(((ret)->len()) - (1));
    auto _unique_13 = *(n);
    switch (_unique_13.kind) {
    case token::Binop : {
      auto op = _unique_13.dat.Binop_dat.op;
      auto _unique_14 = op;
      switch (_unique_14.kind) {
      case binop::Div : {
        (ret)->remove(((ret)->len()) - (1));
        *(state) = (lexing_state){.kind=lexing_state::LINE_COMMENT};
         break;}
      default: {
        binop op = (binop){.kind=binop::Div};
        (ret)->append((token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}});
         break;}
      }
      break;}
    default: {
      binop op = (binop){.kind=binop::Div};
      (ret)->append((token){.kind=token::Binop, .dat={.Binop_dat={.op=op}}});
      break;}
    }
  } else
  if ((c) == (34)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    *(state) = (lexing_state){.kind=lexing_state::LEXING_STRING};
  } else
  if ((c) == (39)) {
    pop_token_stack(cou, ret, last_buffer, line, column, file);
    *(state) = (lexing_state){.kind=lexing_state::LEXING_CHAR};
  } else {
    printf("unexpected character: %c (code: %d).\n", c, (int)c);
    exit(-(1));
  }
  n = (ret)->ith_ref(((ret)->len()) - (1));
  if (!((n)->file)) {
    (n)->file = file;
    (n)->line = line;
    (n)->column = column;
  }
}
toklist lex_string(const char* str){
  toklist ret;
  (ret).init();
  token no = (token){.kind=token::EndOfInput};
  (ret).append(no);
  int cou = 0;
  lexing_state state = (lexing_state){.kind=lexing_state::LEXING_IDENT_OR_INT};
  char* last_buffer = (char*)malloc(100);
  int line = 1;
  int column = 0;
  char c;
  c = *(str);
  while ((c) && ((c) != (EOF))) {
    if ((c) == (10)) {
      line = (line) + (1);
      column = 0;
    }
    lexing_step(&(cou), &(ret), c, last_buffer, &(state), line, column, "<runtime-generated string>");
    str = (str) + (1);
    c = *(str);
  }
  pop_token_stack(&(cou), &(ret), last_buffer, line, column, "<runtime-generated string>");
  (ret).pop();
  free(last_buffer);
  return ret;
}
toklist lex_file(const char* path){
  FILE* fptr = fopen(path, "r");
  if (!(fptr)) {
    printf("%s file failed to open.\n", path);
    exit(-(1));
  }
  toklist ret;
  (ret).init();
  token no = (token){.kind=token::EndOfInput};
  (ret).append(no);
  int cou = 0;
  lexing_state state = (lexing_state){.kind=lexing_state::LEXING_IDENT_OR_INT};
  char* last_buffer = (char*)malloc(100);
  int line = 0;
  int column = 0;
  char c;
  c = fgetc(fptr);
  while ((c) && ((c) != (EOF))) {
    if ((c) == (10)) {
      line = (line) + (1);
      column = 0;
    }
    lexing_step(&(cou), &(ret), c, last_buffer, &(state), line, column, path);
    c = fgetc(fptr);
  }
  pop_token_stack(&(cou), &(ret), last_buffer, line, column, path);
  (ret).pop();
  free(last_buffer);
  return ret;
}
#define dat_t parsing_typ*
#define clist parsing_typlist
struct clist {
  struct _clist {
    dat_t dat;
    _clist* next;
  };
  _clist* l;
  void push(dat_t dat){
    _clist* n = (_clist*)malloc(sizeof(_clist));
    (n)->dat = dat;
    (n)->next = l;
    l = n;
  }
  dat_t pop(){
    dat_t ret = (l)->dat;
    _clist* tmp = (l)->next;
    free(l);
    l = tmp;
    return ret;
  }
  void del(){
    while (l) {
      pop();
    }
  }
  int len(){
    int ret = 0;
    _clist* t;
    t = l;
    while (t) {
      ret = (ret) + (1);
      t = (t)->next;
    }
    return ret;
  }
  dat_t* ith_ref(int ind){
    _clist* t = l;
    int i = ind;
    while ((i) > (0)) {
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      t = (t)->next;
      i = (i) - (1);
    }
    if (!(t)) {
      printf("out of range in list: index %d while len is %d\n", ind, len());
      exit(-(1));
    }
    dat_t* ret = &((t)->dat);
    return ret;
  }
  dat_t ith(int i){
    return *(ith_ref(i));
  }
  void reverse(){
    clist rev;
    (rev).init();
    while (l) {
      (rev).push(pop());
    }
    l = (rev).l;
  }
  clist deepcopy(){
    clist ret;
    (ret).init();
    int i = 0;
    while ((i) < (len())) {
      (ret).push(ith(((len()) - (i)) - (1)));
      i = (i) + (1);
    }
    return ret;
  }
  clist tail(){
    clist ret;
    (ret).l = (l)->next;
    return ret;
  }
  void append(dat_t dat){
    if ((l) == (nullptr)) {
      push(dat);
    } else {
      clist tmp = tail();
      (tmp).append(dat);
      (l)->next = (tmp).l;
    }
  }
  void fuse(clist other){
    if ((l) == (nullptr)) {
      l = (other).l;
    } else {
      clist tmp = tail();
      (tmp).fuse(other);
      (l)->next = (tmp).l;
    }
  }
  dat_t remove(int i){
    if ((i) == (0)) {
      return pop();
    } else {
      clist tmp = tail();
      dat_t ret = (tmp).remove((i) - (1));
      (l)->next = (tmp).l;
      return ret;
    }
  }
  void init(){
    l = nullptr;
  }
};
#undef dat_t
#undef clist
#define dat_t parsing_expr*
#define clist parsing_exprlist
struct clist {
  struct _clist {
    dat_t dat;
    _clist* next;
  };
  _clist* l;
  void push(dat_t dat){
    _clist* n = (_clist*)malloc(sizeof(_clist));
    (n)->dat = dat;
    (n)->next = l;
    l = n;
  }
  dat_t pop(){
    dat_t ret = (l)->dat;
    _clist* tmp = (l)->next;
    free(l);
    l = tmp;
    return ret;
  }
  void del(){
    while (l) {
      pop();
    }
  }
  int len(){
    int ret = 0;
    _clist* t;
    t = l;
    while (t) {
      ret = (ret) + (1);
      t = (t)->next;
    }
    return ret;
  }
  dat_t* ith_ref(int ind){
    _clist* t = l;
    int i = ind;
    while ((i) > (0)) {
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      t = (t)->next;
      i = (i) - (1);
    }
    if (!(t)) {
      printf("out of range in list: index %d while len is %d\n", ind, len());
      exit(-(1));
    }
    dat_t* ret = &((t)->dat);
    return ret;
  }
  dat_t ith(int i){
    return *(ith_ref(i));
  }
  void reverse(){
    clist rev;
    (rev).init();
    while (l) {
      (rev).push(pop());
    }
    l = (rev).l;
  }
  clist deepcopy(){
    clist ret;
    (ret).init();
    int i = 0;
    while ((i) < (len())) {
      (ret).push(ith(((len()) - (i)) - (1)));
      i = (i) + (1);
    }
    return ret;
  }
  clist tail(){
    clist ret;
    (ret).l = (l)->next;
    return ret;
  }
  void append(dat_t dat){
    if ((l) == (nullptr)) {
      push(dat);
    } else {
      clist tmp = tail();
      (tmp).append(dat);
      (l)->next = (tmp).l;
    }
  }
  void fuse(clist other){
    if ((l) == (nullptr)) {
      l = (other).l;
    } else {
      clist tmp = tail();
      (tmp).fuse(other);
      (l)->next = (tmp).l;
    }
  }
  dat_t remove(int i){
    if ((i) == (0)) {
      return pop();
    } else {
      clist tmp = tail();
      dat_t ret = (tmp).remove((i) - (1));
      (l)->next = (tmp).l;
      return ret;
    }
  }
  void init(){
    l = nullptr;
  }
};
#undef dat_t
#undef clist
#define dat_t parsing_instr*
#define clist parsing_instrlist
struct clist {
  struct _clist {
    dat_t dat;
    _clist* next;
  };
  _clist* l;
  void push(dat_t dat){
    _clist* n = (_clist*)malloc(sizeof(_clist));
    (n)->dat = dat;
    (n)->next = l;
    l = n;
  }
  dat_t pop(){
    dat_t ret = (l)->dat;
    _clist* tmp = (l)->next;
    free(l);
    l = tmp;
    return ret;
  }
  void del(){
    while (l) {
      pop();
    }
  }
  int len(){
    int ret = 0;
    _clist* t;
    t = l;
    while (t) {
      ret = (ret) + (1);
      t = (t)->next;
    }
    return ret;
  }
  dat_t* ith_ref(int ind){
    _clist* t = l;
    int i = ind;
    while ((i) > (0)) {
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      t = (t)->next;
      i = (i) - (1);
    }
    if (!(t)) {
      printf("out of range in list: index %d while len is %d\n", ind, len());
      exit(-(1));
    }
    dat_t* ret = &((t)->dat);
    return ret;
  }
  dat_t ith(int i){
    return *(ith_ref(i));
  }
  void reverse(){
    clist rev;
    (rev).init();
    while (l) {
      (rev).push(pop());
    }
    l = (rev).l;
  }
  clist deepcopy(){
    clist ret;
    (ret).init();
    int i = 0;
    while ((i) < (len())) {
      (ret).push(ith(((len()) - (i)) - (1)));
      i = (i) + (1);
    }
    return ret;
  }
  clist tail(){
    clist ret;
    (ret).l = (l)->next;
    return ret;
  }
  void append(dat_t dat){
    if ((l) == (nullptr)) {
      push(dat);
    } else {
      clist tmp = tail();
      (tmp).append(dat);
      (l)->next = (tmp).l;
    }
  }
  void fuse(clist other){
    if ((l) == (nullptr)) {
      l = (other).l;
    } else {
      clist tmp = tail();
      (tmp).fuse(other);
      (l)->next = (tmp).l;
    }
  }
  dat_t remove(int i){
    if ((i) == (0)) {
      return pop();
    } else {
      clist tmp = tail();
      dat_t ret = (tmp).remove((i) - (1));
      (l)->next = (tmp).l;
      return ret;
    }
  }
  void init(){
    l = nullptr;
  }
};
#undef dat_t
#undef clist
#define dat_t parsing_decl*
#define clist parsing_decllist
struct clist {
  struct _clist {
    dat_t dat;
    _clist* next;
  };
  _clist* l;
  void push(dat_t dat){
    _clist* n = (_clist*)malloc(sizeof(_clist));
    (n)->dat = dat;
    (n)->next = l;
    l = n;
  }
  dat_t pop(){
    dat_t ret = (l)->dat;
    _clist* tmp = (l)->next;
    free(l);
    l = tmp;
    return ret;
  }
  void del(){
    while (l) {
      pop();
    }
  }
  int len(){
    int ret = 0;
    _clist* t;
    t = l;
    while (t) {
      ret = (ret) + (1);
      t = (t)->next;
    }
    return ret;
  }
  dat_t* ith_ref(int ind){
    _clist* t = l;
    int i = ind;
    while ((i) > (0)) {
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      t = (t)->next;
      i = (i) - (1);
    }
    if (!(t)) {
      printf("out of range in list: index %d while len is %d\n", ind, len());
      exit(-(1));
    }
    dat_t* ret = &((t)->dat);
    return ret;
  }
  dat_t ith(int i){
    return *(ith_ref(i));
  }
  void reverse(){
    clist rev;
    (rev).init();
    while (l) {
      (rev).push(pop());
    }
    l = (rev).l;
  }
  clist deepcopy(){
    clist ret;
    (ret).init();
    int i = 0;
    while ((i) < (len())) {
      (ret).push(ith(((len()) - (i)) - (1)));
      i = (i) + (1);
    }
    return ret;
  }
  clist tail(){
    clist ret;
    (ret).l = (l)->next;
    return ret;
  }
  void append(dat_t dat){
    if ((l) == (nullptr)) {
      push(dat);
    } else {
      clist tmp = tail();
      (tmp).append(dat);
      (l)->next = (tmp).l;
    }
  }
  void fuse(clist other){
    if ((l) == (nullptr)) {
      l = (other).l;
    } else {
      clist tmp = tail();
      (tmp).fuse(other);
      (l)->next = (tmp).l;
    }
  }
  dat_t remove(int i){
    if ((i) == (0)) {
      return pop();
    } else {
      clist tmp = tail();
      dat_t ret = (tmp).remove((i) - (1));
      (l)->next = (tmp).l;
      return ret;
    }
  }
  void init(){
    l = nullptr;
  }
};
#undef dat_t
#undef clist
#define dat_t match_branch*
#define clist match_branches_list
struct clist {
  struct _clist {
    dat_t dat;
    _clist* next;
  };
  _clist* l;
  void push(dat_t dat){
    _clist* n = (_clist*)malloc(sizeof(_clist));
    (n)->dat = dat;
    (n)->next = l;
    l = n;
  }
  dat_t pop(){
    dat_t ret = (l)->dat;
    _clist* tmp = (l)->next;
    free(l);
    l = tmp;
    return ret;
  }
  void del(){
    while (l) {
      pop();
    }
  }
  int len(){
    int ret = 0;
    _clist* t;
    t = l;
    while (t) {
      ret = (ret) + (1);
      t = (t)->next;
    }
    return ret;
  }
  dat_t* ith_ref(int ind){
    _clist* t = l;
    int i = ind;
    while ((i) > (0)) {
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      t = (t)->next;
      i = (i) - (1);
    }
    if (!(t)) {
      printf("out of range in list: index %d while len is %d\n", ind, len());
      exit(-(1));
    }
    dat_t* ret = &((t)->dat);
    return ret;
  }
  dat_t ith(int i){
    return *(ith_ref(i));
  }
  void reverse(){
    clist rev;
    (rev).init();
    while (l) {
      (rev).push(pop());
    }
    l = (rev).l;
  }
  clist deepcopy(){
    clist ret;
    (ret).init();
    int i = 0;
    while ((i) < (len())) {
      (ret).push(ith(((len()) - (i)) - (1)));
      i = (i) + (1);
    }
    return ret;
  }
  clist tail(){
    clist ret;
    (ret).l = (l)->next;
    return ret;
  }
  void append(dat_t dat){
    if ((l) == (nullptr)) {
      push(dat);
    } else {
      clist tmp = tail();
      (tmp).append(dat);
      (l)->next = (tmp).l;
    }
  }
  void fuse(clist other){
    if ((l) == (nullptr)) {
      l = (other).l;
    } else {
      clist tmp = tail();
      (tmp).fuse(other);
      (l)->next = (tmp).l;
    }
  }
  dat_t remove(int i){
    if ((i) == (0)) {
      return pop();
    } else {
      clist tmp = tail();
      dat_t ret = (tmp).remove((i) - (1));
      (l)->next = (tmp).l;
      return ret;
    }
  }
  void init(){
    l = nullptr;
  }
};
#undef dat_t
#undef clist
#define dat_t type_constr*
#define clist type_constr_list
struct clist {
  struct _clist {
    dat_t dat;
    _clist* next;
  };
  _clist* l;
  void push(dat_t dat){
    _clist* n = (_clist*)malloc(sizeof(_clist));
    (n)->dat = dat;
    (n)->next = l;
    l = n;
  }
  dat_t pop(){
    dat_t ret = (l)->dat;
    _clist* tmp = (l)->next;
    free(l);
    l = tmp;
    return ret;
  }
  void del(){
    while (l) {
      pop();
    }
  }
  int len(){
    int ret = 0;
    _clist* t;
    t = l;
    while (t) {
      ret = (ret) + (1);
      t = (t)->next;
    }
    return ret;
  }
  dat_t* ith_ref(int ind){
    _clist* t = l;
    int i = ind;
    while ((i) > (0)) {
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      t = (t)->next;
      i = (i) - (1);
    }
    if (!(t)) {
      printf("out of range in list: index %d while len is %d\n", ind, len());
      exit(-(1));
    }
    dat_t* ret = &((t)->dat);
    return ret;
  }
  dat_t ith(int i){
    return *(ith_ref(i));
  }
  void reverse(){
    clist rev;
    (rev).init();
    while (l) {
      (rev).push(pop());
    }
    l = (rev).l;
  }
  clist deepcopy(){
    clist ret;
    (ret).init();
    int i = 0;
    while ((i) < (len())) {
      (ret).push(ith(((len()) - (i)) - (1)));
      i = (i) + (1);
    }
    return ret;
  }
  clist tail(){
    clist ret;
    (ret).l = (l)->next;
    return ret;
  }
  void append(dat_t dat){
    if ((l) == (nullptr)) {
      push(dat);
    } else {
      clist tmp = tail();
      (tmp).append(dat);
      (l)->next = (tmp).l;
    }
  }
  void fuse(clist other){
    if ((l) == (nullptr)) {
      l = (other).l;
    } else {
      clist tmp = tail();
      (tmp).fuse(other);
      (l)->next = (tmp).l;
    }
  }
  dat_t remove(int i){
    if ((i) == (0)) {
      return pop();
    } else {
      clist tmp = tail();
      dat_t ret = (tmp).remove((i) - (1));
      (l)->next = (tmp).l;
      return ret;
    }
  }
  void init(){
    l = nullptr;
  }
};
#undef dat_t
#undef clist
struct parsing_typ {
  enum { Tvoid, Tchar, Tbool, Tint, Tptr, Tfunptr, Tident, Tconst, Typeof } kind;
  union {
    struct {
      parsing_typ* t;
    } Tptr_dat;
    struct {
      parsing_typ* ret_t;
      parsing_typlist args_t;
    } Tfunptr_dat;
    struct {
      const char* name;
    } Tident_dat;
    struct {
      parsing_typ* t;
    } Tconst_dat;
    struct {
      parsing_expr* e;
    } Typeof_dat;
   } dat;
};
struct parsing_expr {
  enum { Vint, Vstr, Ident, Binop, Unop, Field, Arrow, Array, Fcall, Typecast, IndConstr } kind;
  union {
    struct {
      int i;
    } Vint_dat;
    struct {
      const char* str;
    } Vstr_dat;
    struct {
      const char* str;
    } Ident_dat;
    struct {
      parsing_expr* e1;
      binop op;
      parsing_expr* e2;
    } Binop_dat;
    struct {
      unop op;
      parsing_expr* e;
    } Unop_dat;
    struct {
      parsing_expr* e;
      const char* field;
    } Field_dat;
    struct {
      parsing_expr* e;
      const char* field;
    } Arrow_dat;
    struct {
      parsing_expr* arr;
      parsing_expr* ind;
    } Array_dat;
    struct {
      parsing_expr* func;
      parsing_exprlist args;
    } Fcall_dat;
    struct {
      parsing_expr* e;
      parsing_typ t;
    } Typecast_dat;
    struct {
      parsing_typ t;
      const char* constr;
      string_list args;
    } IndConstr_dat;
   } dat;
};
struct type_constr {
  const char* name;
  parsing_decllist fields;
};
struct parsing_decl {
  enum { Var, Func, Type, Include_C, Static, Templated, Specialize } kind;
  union {
    struct {
      parsing_typ t;
      const char* name;
      parsing_expr* vlue;
    } Var_dat;
    struct {
      const char* name;
      parsing_typ ret_t;
      parsing_decllist args_decls;
      parsing_instrlist instrs;
    } Func_dat;
    struct {
      const char* name;
      type_constr_list constrs;
      parsing_decllist other_decls;
    } Type_dat;
    struct {
      const char* file;
    } Include_C_dat;
    struct {
      parsing_decl* d;
    } Static_dat;
    struct {
      parsing_decl* d;
      string_list param_names;
      const char* name;
    } Templated_dat;
    struct {
      const char* templated_t;
      parsing_typlist params;
      const char* newname;
    } Specialize_dat;
   } dat;
};
struct match_branch {
  const char* matched_symb;
  parsing_instrlist instrs;
  string_list fields;
};
struct parsing_instr {
  enum { Decl, Return, Set, If, While, Match, Fcall } kind;
  union {
    struct {
      parsing_decl d;
    } Decl_dat;
    struct {
      parsing_expr* e;
    } Return_dat;
    struct {
      parsing_expr l;
      parsing_expr r;
    } Set_dat;
    struct {
      parsing_expr b;
      parsing_instrlist truebrc;
      parsing_instrlist falsebrc;
    } If_dat;
    struct {
      parsing_expr b;
      parsing_instrlist loop;
    } While_dat;
    struct {
      parsing_typ t;
      parsing_expr e;
      match_branches_list branches;
    } Match_dat;
    struct {
      parsing_expr call;
    } Fcall_dat;
   } dat;
};
struct parsing_ast {
  parsing_decllist decls;
};
int ident_level = 0;
void print_ident(FILE* fptr){
  int i = ident_level;
  while ((0) < (i)) {
    fprintf(fptr, "    ");
    i = (i) - (1);
  }
}
void add_ident(int i){
  ident_level = (ident_level) + (i);
}
int unique_name_count = 0;
char* new_unique_name(){
  char* ret = (char*)malloc(((9) + (log10((unique_name_count) + (1)))) + (1));
  sprintf(ret, "_unique_%d", unique_name_count);
  unique_name_count = (unique_name_count) + (1);
  return ret;
}
#define mdat_t const char*
#define stringMap strstrmap
struct stringMap {
  #define dat_t mdat_t
  #define clist m_datlist
  struct clist {
    struct _clist {
      dat_t dat;
      _clist* next;
    };
    _clist* l;
    void push(dat_t dat){
      _clist* n = (_clist*)malloc(sizeof(_clist));
      (n)->dat = dat;
      (n)->next = l;
      l = n;
    }
    dat_t pop(){
      dat_t ret = (l)->dat;
      _clist* tmp = (l)->next;
      free(l);
      l = tmp;
      return ret;
    }
    void del(){
      while (l) {
        pop();
      }
    }
    int len(){
      int ret = 0;
      _clist* t;
      t = l;
      while (t) {
        ret = (ret) + (1);
        t = (t)->next;
      }
      return ret;
    }
    dat_t* ith_ref(int ind){
      _clist* t = l;
      int i = ind;
      while ((i) > (0)) {
        if (!(t)) {
          printf("out of range in list: index %d while len is %d\n", ind, len());
          exit(-(1));
        }
        t = (t)->next;
        i = (i) - (1);
      }
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      dat_t* ret = &((t)->dat);
      return ret;
    }
    dat_t ith(int i){
      return *(ith_ref(i));
    }
    void reverse(){
      clist rev;
      (rev).init();
      while (l) {
        (rev).push(pop());
      }
      l = (rev).l;
    }
    clist deepcopy(){
      clist ret;
      (ret).init();
      int i = 0;
      while ((i) < (len())) {
        (ret).push(ith(((len()) - (i)) - (1)));
        i = (i) + (1);
      }
      return ret;
    }
    clist tail(){
      clist ret;
      (ret).l = (l)->next;
      return ret;
    }
    void append(dat_t dat){
      if ((l) == (nullptr)) {
        push(dat);
      } else {
        clist tmp = tail();
        (tmp).append(dat);
        (l)->next = (tmp).l;
      }
    }
    void fuse(clist other){
      if ((l) == (nullptr)) {
        l = (other).l;
      } else {
        clist tmp = tail();
        (tmp).fuse(other);
        (l)->next = (tmp).l;
      }
    }
    dat_t remove(int i){
      if ((i) == (0)) {
        return pop();
      } else {
        clist tmp = tail();
        dat_t ret = (tmp).remove((i) - (1));
        (l)->next = (tmp).l;
        return ret;
      }
    }
    void init(){
      l = nullptr;
    }
  };
  #undef dat_t
  #undef clist
  string_list keys;
  m_datlist vlues;
  void init(){
    (keys).init();
    (vlues).init();
  }
  void set(const char* key, mdat_t val){
    int i = string_list_find(keys, key);
    if ((i) < (0)) {
      i = (keys).len();
      (keys).append(key);
      (vlues).append(val);
    } else
    *((vlues).ith_ref(i)) = val;
  }
  mdat_t* get(const char* key){
    int i = string_list_find(keys, key);
    if ((i) < (0)) {
      return nullptr;
    } else
    return (vlues).ith_ref(i);
  }
};
#undef mdat_t
#undef stringMap
#define dat_t c_typ*
#define clist c_typlist
struct clist {
  struct _clist {
    dat_t dat;
    _clist* next;
  };
  _clist* l;
  void push(dat_t dat){
    _clist* n = (_clist*)malloc(sizeof(_clist));
    (n)->dat = dat;
    (n)->next = l;
    l = n;
  }
  dat_t pop(){
    dat_t ret = (l)->dat;
    _clist* tmp = (l)->next;
    free(l);
    l = tmp;
    return ret;
  }
  void del(){
    while (l) {
      pop();
    }
  }
  int len(){
    int ret = 0;
    _clist* t;
    t = l;
    while (t) {
      ret = (ret) + (1);
      t = (t)->next;
    }
    return ret;
  }
  dat_t* ith_ref(int ind){
    _clist* t = l;
    int i = ind;
    while ((i) > (0)) {
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      t = (t)->next;
      i = (i) - (1);
    }
    if (!(t)) {
      printf("out of range in list: index %d while len is %d\n", ind, len());
      exit(-(1));
    }
    dat_t* ret = &((t)->dat);
    return ret;
  }
  dat_t ith(int i){
    return *(ith_ref(i));
  }
  void reverse(){
    clist rev;
    (rev).init();
    while (l) {
      (rev).push(pop());
    }
    l = (rev).l;
  }
  clist deepcopy(){
    clist ret;
    (ret).init();
    int i = 0;
    while ((i) < (len())) {
      (ret).push(ith(((len()) - (i)) - (1)));
      i = (i) + (1);
    }
    return ret;
  }
  clist tail(){
    clist ret;
    (ret).l = (l)->next;
    return ret;
  }
  void append(dat_t dat){
    if ((l) == (nullptr)) {
      push(dat);
    } else {
      clist tmp = tail();
      (tmp).append(dat);
      (l)->next = (tmp).l;
    }
  }
  void fuse(clist other){
    if ((l) == (nullptr)) {
      l = (other).l;
    } else {
      clist tmp = tail();
      (tmp).fuse(other);
      (l)->next = (tmp).l;
    }
  }
  dat_t remove(int i){
    if ((i) == (0)) {
      return pop();
    } else {
      clist tmp = tail();
      dat_t ret = (tmp).remove((i) - (1));
      (l)->next = (tmp).l;
      return ret;
    }
  }
  void init(){
    l = nullptr;
  }
};
#undef dat_t
#undef clist
#define dat_t switch_branch*
#define clist switch_branch_list
struct clist {
  struct _clist {
    dat_t dat;
    _clist* next;
  };
  _clist* l;
  void push(dat_t dat){
    _clist* n = (_clist*)malloc(sizeof(_clist));
    (n)->dat = dat;
    (n)->next = l;
    l = n;
  }
  dat_t pop(){
    dat_t ret = (l)->dat;
    _clist* tmp = (l)->next;
    free(l);
    l = tmp;
    return ret;
  }
  void del(){
    while (l) {
      pop();
    }
  }
  int len(){
    int ret = 0;
    _clist* t;
    t = l;
    while (t) {
      ret = (ret) + (1);
      t = (t)->next;
    }
    return ret;
  }
  dat_t* ith_ref(int ind){
    _clist* t = l;
    int i = ind;
    while ((i) > (0)) {
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      t = (t)->next;
      i = (i) - (1);
    }
    if (!(t)) {
      printf("out of range in list: index %d while len is %d\n", ind, len());
      exit(-(1));
    }
    dat_t* ret = &((t)->dat);
    return ret;
  }
  dat_t ith(int i){
    return *(ith_ref(i));
  }
  void reverse(){
    clist rev;
    (rev).init();
    while (l) {
      (rev).push(pop());
    }
    l = (rev).l;
  }
  clist deepcopy(){
    clist ret;
    (ret).init();
    int i = 0;
    while ((i) < (len())) {
      (ret).push(ith(((len()) - (i)) - (1)));
      i = (i) + (1);
    }
    return ret;
  }
  clist tail(){
    clist ret;
    (ret).l = (l)->next;
    return ret;
  }
  void append(dat_t dat){
    if ((l) == (nullptr)) {
      push(dat);
    } else {
      clist tmp = tail();
      (tmp).append(dat);
      (l)->next = (tmp).l;
    }
  }
  void fuse(clist other){
    if ((l) == (nullptr)) {
      l = (other).l;
    } else {
      clist tmp = tail();
      (tmp).fuse(other);
      (l)->next = (tmp).l;
    }
  }
  dat_t remove(int i){
    if ((i) == (0)) {
      return pop();
    } else {
      clist tmp = tail();
      dat_t ret = (tmp).remove((i) - (1));
      (l)->next = (tmp).l;
      return ret;
    }
  }
  void init(){
    l = nullptr;
  }
};
#undef dat_t
#undef clist
#define dat_t c_decl*
#define clist c_decllist
struct clist {
  struct _clist {
    dat_t dat;
    _clist* next;
  };
  _clist* l;
  void push(dat_t dat){
    _clist* n = (_clist*)malloc(sizeof(_clist));
    (n)->dat = dat;
    (n)->next = l;
    l = n;
  }
  dat_t pop(){
    dat_t ret = (l)->dat;
    _clist* tmp = (l)->next;
    free(l);
    l = tmp;
    return ret;
  }
  void del(){
    while (l) {
      pop();
    }
  }
  int len(){
    int ret = 0;
    _clist* t;
    t = l;
    while (t) {
      ret = (ret) + (1);
      t = (t)->next;
    }
    return ret;
  }
  dat_t* ith_ref(int ind){
    _clist* t = l;
    int i = ind;
    while ((i) > (0)) {
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      t = (t)->next;
      i = (i) - (1);
    }
    if (!(t)) {
      printf("out of range in list: index %d while len is %d\n", ind, len());
      exit(-(1));
    }
    dat_t* ret = &((t)->dat);
    return ret;
  }
  dat_t ith(int i){
    return *(ith_ref(i));
  }
  void reverse(){
    clist rev;
    (rev).init();
    while (l) {
      (rev).push(pop());
    }
    l = (rev).l;
  }
  clist deepcopy(){
    clist ret;
    (ret).init();
    int i = 0;
    while ((i) < (len())) {
      (ret).push(ith(((len()) - (i)) - (1)));
      i = (i) + (1);
    }
    return ret;
  }
  clist tail(){
    clist ret;
    (ret).l = (l)->next;
    return ret;
  }
  void append(dat_t dat){
    if ((l) == (nullptr)) {
      push(dat);
    } else {
      clist tmp = tail();
      (tmp).append(dat);
      (l)->next = (tmp).l;
    }
  }
  void fuse(clist other){
    if ((l) == (nullptr)) {
      l = (other).l;
    } else {
      clist tmp = tail();
      (tmp).fuse(other);
      (l)->next = (tmp).l;
    }
  }
  dat_t remove(int i){
    if ((i) == (0)) {
      return pop();
    } else {
      clist tmp = tail();
      dat_t ret = (tmp).remove((i) - (1));
      (l)->next = (tmp).l;
      return ret;
    }
  }
  void init(){
    l = nullptr;
  }
};
#undef dat_t
#undef clist
#define dat_t c_instr*
#define clist c_instrlist
struct clist {
  struct _clist {
    dat_t dat;
    _clist* next;
  };
  _clist* l;
  void push(dat_t dat){
    _clist* n = (_clist*)malloc(sizeof(_clist));
    (n)->dat = dat;
    (n)->next = l;
    l = n;
  }
  dat_t pop(){
    dat_t ret = (l)->dat;
    _clist* tmp = (l)->next;
    free(l);
    l = tmp;
    return ret;
  }
  void del(){
    while (l) {
      pop();
    }
  }
  int len(){
    int ret = 0;
    _clist* t;
    t = l;
    while (t) {
      ret = (ret) + (1);
      t = (t)->next;
    }
    return ret;
  }
  dat_t* ith_ref(int ind){
    _clist* t = l;
    int i = ind;
    while ((i) > (0)) {
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      t = (t)->next;
      i = (i) - (1);
    }
    if (!(t)) {
      printf("out of range in list: index %d while len is %d\n", ind, len());
      exit(-(1));
    }
    dat_t* ret = &((t)->dat);
    return ret;
  }
  dat_t ith(int i){
    return *(ith_ref(i));
  }
  void reverse(){
    clist rev;
    (rev).init();
    while (l) {
      (rev).push(pop());
    }
    l = (rev).l;
  }
  clist deepcopy(){
    clist ret;
    (ret).init();
    int i = 0;
    while ((i) < (len())) {
      (ret).push(ith(((len()) - (i)) - (1)));
      i = (i) + (1);
    }
    return ret;
  }
  clist tail(){
    clist ret;
    (ret).l = (l)->next;
    return ret;
  }
  void append(dat_t dat){
    if ((l) == (nullptr)) {
      push(dat);
    } else {
      clist tmp = tail();
      (tmp).append(dat);
      (l)->next = (tmp).l;
    }
  }
  void fuse(clist other){
    if ((l) == (nullptr)) {
      l = (other).l;
    } else {
      clist tmp = tail();
      (tmp).fuse(other);
      (l)->next = (tmp).l;
    }
  }
  dat_t remove(int i){
    if ((i) == (0)) {
      return pop();
    } else {
      clist tmp = tail();
      dat_t ret = (tmp).remove((i) - (1));
      (l)->next = (tmp).l;
      return ret;
    }
  }
  void init(){
    l = nullptr;
  }
};
#undef dat_t
#undef clist
#define dat_t c_expr*
#define clist c_exprlist
struct clist {
  struct _clist {
    dat_t dat;
    _clist* next;
  };
  _clist* l;
  void push(dat_t dat){
    _clist* n = (_clist*)malloc(sizeof(_clist));
    (n)->dat = dat;
    (n)->next = l;
    l = n;
  }
  dat_t pop(){
    dat_t ret = (l)->dat;
    _clist* tmp = (l)->next;
    free(l);
    l = tmp;
    return ret;
  }
  void del(){
    while (l) {
      pop();
    }
  }
  int len(){
    int ret = 0;
    _clist* t;
    t = l;
    while (t) {
      ret = (ret) + (1);
      t = (t)->next;
    }
    return ret;
  }
  dat_t* ith_ref(int ind){
    _clist* t = l;
    int i = ind;
    while ((i) > (0)) {
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      t = (t)->next;
      i = (i) - (1);
    }
    if (!(t)) {
      printf("out of range in list: index %d while len is %d\n", ind, len());
      exit(-(1));
    }
    dat_t* ret = &((t)->dat);
    return ret;
  }
  dat_t ith(int i){
    return *(ith_ref(i));
  }
  void reverse(){
    clist rev;
    (rev).init();
    while (l) {
      (rev).push(pop());
    }
    l = (rev).l;
  }
  clist deepcopy(){
    clist ret;
    (ret).init();
    int i = 0;
    while ((i) < (len())) {
      (ret).push(ith(((len()) - (i)) - (1)));
      i = (i) + (1);
    }
    return ret;
  }
  clist tail(){
    clist ret;
    (ret).l = (l)->next;
    return ret;
  }
  void append(dat_t dat){
    if ((l) == (nullptr)) {
      push(dat);
    } else {
      clist tmp = tail();
      (tmp).append(dat);
      (l)->next = (tmp).l;
    }
  }
  void fuse(clist other){
    if ((l) == (nullptr)) {
      l = (other).l;
    } else {
      clist tmp = tail();
      (tmp).fuse(other);
      (l)->next = (tmp).l;
    }
  }
  dat_t remove(int i){
    if ((i) == (0)) {
      return pop();
    } else {
      clist tmp = tail();
      dat_t ret = (tmp).remove((i) - (1));
      (l)->next = (tmp).l;
      return ret;
    }
  }
  void init(){
    l = nullptr;
  }
};
#undef dat_t
#undef clist
struct c_typ {
  enum { Tvoid, Tchar, Tbool, Tint, Tptr, Tfunptr, Tident } kind;
  union {
    struct {
      c_typ* t;
    } Tptr_dat;
    struct {
      c_typ* ret_t;
      c_typlist args_t;
    } Tfunptr_dat;
    struct {
      const char* name;
    } Tident_dat;
   } dat;
  char* decl_to_string(const char* varname){
    char* ret = nullptr;
    auto _unique_15 = *(this);
    switch (_unique_15.kind) {
    case c_typ::Tvoid : {
      ret = (char*)malloc((strlen(varname)) + (6));
      sprintf(ret, "void %s", varname);
      return ret;
      break;}
    case c_typ::Tchar : {
      ret = (char*)malloc((strlen(varname)) + (6));
      sprintf(ret, "char %s", varname);
      return ret;
      break;}
    case c_typ::Tbool : {
      ret = (char*)malloc((strlen(varname)) + (6));
      sprintf(ret, "bool %s", varname);
      return ret;
      break;}
    case c_typ::Tint : {
      ret = (char*)malloc((strlen(varname)) + (5));
      sprintf(ret, "int %s", varname);
      return ret;
      break;}
    case c_typ::Tident : {
      auto name = _unique_15.dat.Tident_dat.name;
      ret = (char*)malloc(((strlen(name)) + (strlen(varname))) + (9));
      sprintf(ret, "%s %s", name, varname);
      return ret;
      break;}
    case c_typ::Tptr : {
      auto t = _unique_15.dat.Tptr_dat.t;
      char* tmp = (char*)malloc((strlen(varname)) + (2));
      sprintf(tmp, "*%s", varname);
      char* ret = (t)->decl_to_string(tmp);
      free(tmp);
      return ret;
      break;}
    case c_typ::Tfunptr : {
      auto ret_t = _unique_15.dat.Tfunptr_dat.ret_t;
      auto args_t = _unique_15.dat.Tfunptr_dat.args_t;
      int totsize = 0;
      char** tmp = (char**)malloc((args_t).len());
      int i = 0;
      while ((i) < ((args_t).len())) {
        tmp[i] = ((args_t).ith(i))->decl_to_string("");
        totsize = ((totsize) + (strlen(tmp[i]))) + (2);
        i = (i) + (1);
      }
      char* argsdecl = (char*)malloc((((totsize) + (1)) + (3)) + (strlen(varname)));
      sprintf(argsdecl, "(*%s)(", varname);
      i = 0;
      int offset = (strlen(varname)) + (4);
      while ((i) < ((args_t).len())) {
        strcpy((argsdecl) + (offset), tmp[i]);
        offset = (offset) + (strlen(tmp[i]));
        free(tmp[i]);
        i = (i) + (1);
      }
      free(tmp);
      argsdecl[offset] = 41;
      argsdecl[(offset) + (1)] = 0;
      ret = (ret_t)->decl_to_string(argsdecl);
      free(argsdecl);
      return ret;
      break;}
    default:
      printf("error: no valid match branch at line %d of file %s", __LINE__, __FILE__);
      exit(EXIT_FAILURE);
    }
  }
};
struct c_expr {
  enum { Vint, Vstr, Ident, Binop, Unop, Field, Fcall, Typecast } kind;
  union {
    struct {
      int i;
    } Vint_dat;
    struct {
      const char* str;
    } Vstr_dat;
    struct {
      const char* str;
    } Ident_dat;
    struct {
      c_expr* e1;
      binop op;
      c_expr* e2;
    } Binop_dat;
    struct {
      unop op;
      c_expr* e;
    } Unop_dat;
    struct {
      c_expr* e;
      const char* field;
    } Field_dat;
    struct {
      c_expr* func;
      c_exprlist args;
    } Fcall_dat;
    struct {
      c_expr* e;
      c_typ t;
    } Typecast_dat;
   } dat;
  void print_to_file(FILE* fptr){
    auto _unique_16 = *(this);
    switch (_unique_16.kind) {
    case c_expr::Vint : {
      auto i = _unique_16.dat.Vint_dat.i;
      fprintf(fptr, "%d", i);
      break;}
    case c_expr::Vstr : {
      auto str = _unique_16.dat.Vstr_dat.str;
      fprintf(fptr, "\"%s\"", str);
      break;}
    case c_expr::Ident : {
      auto str = _unique_16.dat.Ident_dat.str;
      fprintf(fptr, "%s", str);
      break;}
    case c_expr::Binop : {
      auto e1 = _unique_16.dat.Binop_dat.e1;
      auto op = _unique_16.dat.Binop_dat.op;
      auto e2 = _unique_16.dat.Binop_dat.e2;
      fprintf(fptr, "(");
      (e1)->print_to_file(fptr);
      fprintf(fptr, ") ");
      (op).fprint(fptr);
      fprintf(fptr, " (");
      (e2)->print_to_file(fptr);
      fprintf(fptr, ")");
      break;}
    case c_expr::Unop : {
      auto op = _unique_16.dat.Unop_dat.op;
      auto e = _unique_16.dat.Unop_dat.e;
      (op).fprint(fptr);
      fprintf(fptr, "(");
      (e)->print_to_file(fptr);
      fprintf(fptr, ")");
      break;}
    case c_expr::Field : {
      auto e = _unique_16.dat.Field_dat.e;
      auto field = _unique_16.dat.Field_dat.field;
      (e)->print_to_file(fptr);
      fprintf(fptr, ".%s", field);
      break;}
    case c_expr::Fcall : {
      auto func = _unique_16.dat.Fcall_dat.func;
      auto args = _unique_16.dat.Fcall_dat.args;
      (func)->print_to_file(fptr);
      fprintf(fptr, "(");
      int i = 0;
      while ((i) < ((args).len())) {
        if (i) {
          fprintf(fptr, ", ");
        }
        ((args).ith(i))->print_to_file(fptr);
        i = (i) + (1);
      }
      fprintf(fptr, ")");
      break;}
    case c_expr::Typecast : {
      auto e = _unique_16.dat.Typecast_dat.e;
      auto t = _unique_16.dat.Typecast_dat.t;
      char* tmp = (t).decl_to_string("");
      fprintf(fptr, "(%s)(", tmp);
      free(tmp);
      (e)->print_to_file(fptr);
      fprintf(fptr, ")");
      break;}
    default:
      printf("error: no valid match branch at line %d of file %s", __LINE__, __FILE__);
      exit(EXIT_FAILURE);
    }
  }
};
struct c_decl {
  enum { Var, Func, Struct, Enum, Union, Include_C } kind;
  union {
    struct {
      c_typ t;
      const char* name;
      c_expr* vlue;
    } Var_dat;
    struct {
      const char* name;
      c_typ ret_t;
      c_decllist args_decls;
      c_instrlist instrs;
    } Func_dat;
    struct {
      const char* name;
      c_decllist inner_decls;
    } Struct_dat;
    struct {
      const char* name;
      string_list values;
    } Enum_dat;
    struct {
      const char* name;
      c_decllist inner_decls;
    } Union_dat;
    struct {
      const char* file;
    } Include_C_dat;
   } dat;
  void print_to_file(FILE* fptr, bool print_semicolon = true){
    auto _unique_17 = *(this);
    switch (_unique_17.kind) {
    case c_decl::Include_C : {
      auto file = _unique_17.dat.Include_C_dat.file;
      break;}
    case c_decl::Var : {
      auto t = _unique_17.dat.Var_dat.t;
      auto name = _unique_17.dat.Var_dat.name;
      auto vlue = _unique_17.dat.Var_dat.vlue;
      char* tmp = (t).decl_to_string(name);
      if (vlue) {
        fprintf(fptr, "%s = ", tmp);
        (vlue)->print_to_file(fptr);
      } else
      fprintf(fptr, "%s", tmp);
      if (print_semicolon) {
        fprintf(fptr, ";\n");
      }
      free(tmp);
      break;}
    case c_decl::Func : {
      auto name = _unique_17.dat.Func_dat.name;
      auto ret_t = _unique_17.dat.Func_dat.ret_t;
      auto args_decls = _unique_17.dat.Func_dat.args_decls;
      auto instrs = _unique_17.dat.Func_dat.instrs;
      (this)->print_prototype_to_file(fptr, false);
      fprintf(fptr, "{\n");
      add_ident(1);
      int i = 0;
      while ((i) < ((instrs).len())) {
        print_c_instr_to_file(fptr, (instrs).ith(i));
        i = (i) + (1);
      }
      add_ident(-(1));
      fprintf(fptr, "}\n");
      break;}
    case c_decl::Struct : {
      auto name = _unique_17.dat.Struct_dat.name;
      auto inner_decls = _unique_17.dat.Struct_dat.inner_decls;
      fprintf(fptr, "struct %s {\n", name);
      int i = 0;
      while ((i) < ((inner_decls).len())) {
        fprintf(fptr, "   ");
        ((inner_decls).ith(i))->print_to_file(fptr);
        i = (i) + (1);
      }
      fprintf(fptr, "};\n");
      break;}
    case c_decl::Union : {
      auto name = _unique_17.dat.Union_dat.name;
      auto inner_decls = _unique_17.dat.Union_dat.inner_decls;
      fprintf(fptr, "union %s {\n", name);
      int i = 0;
      while ((i) < ((inner_decls).len())) {
        fprintf(fptr, "   ");
        ((inner_decls).ith(i))->print_to_file(fptr);
        i = (i) + (1);
      }
      fprintf(fptr, "};\n");
      break;}
    case c_decl::Enum : {
      auto name = _unique_17.dat.Enum_dat.name;
      auto values = _unique_17.dat.Enum_dat.values;
      fprintf(fptr, "enum %s { ", name);
      int i = 0;
      while ((i) < ((values).len())) {
        if (i) {
          fprintf(fptr, ", ");
        }
        fprintf(fptr, "%s", (values).ith(i));
        i = (i) + (1);
      }
      fprintf(fptr, " };\n");
      break;}
    default:
      printf("error: no valid match branch at line %d of file %s", __LINE__, __FILE__);
      exit(EXIT_FAILURE);
    }
  }
  void print_prototype_to_file(FILE* fptr, bool print_semicolon = true){
    auto _unique_18 = *(this);
    switch (_unique_18.kind) {
    case c_decl::Include_C : {
      auto file = _unique_18.dat.Include_C_dat.file;
      fprintf(fptr, "#include <%s>\n", file);
      break;}
    case c_decl::Var : {
      auto t = _unique_18.dat.Var_dat.t;
      auto name = _unique_18.dat.Var_dat.name;
      auto vlue = _unique_18.dat.Var_dat.vlue;
      break;}
    case c_decl::Func : {
      auto name = _unique_18.dat.Func_dat.name;
      auto ret_t = _unique_18.dat.Func_dat.ret_t;
      auto args_decls = _unique_18.dat.Func_dat.args_decls;
      auto instrs = _unique_18.dat.Func_dat.instrs;
      char* tmp = (ret_t).decl_to_string(name);
      fprintf(fptr, "%s(", tmp);
      free(tmp);
      int i = 0;
      while ((i) < ((args_decls).len())) {
        if (i) {
          fprintf(fptr, ", ");
        }
        ((args_decls).ith(i))->print_to_file(fptr, false);
        i = (i) + (1);
      }
      fprintf(fptr, ")");
      if (print_semicolon) {
        fprintf(fptr, ";\n");
      }
      break;}
    case c_decl::Struct : {
      auto name = _unique_18.dat.Struct_dat.name;
      auto inner_decls = _unique_18.dat.Struct_dat.inner_decls;
      fprintf(fptr, "struct %s;\n", name);
      break;}
    case c_decl::Union : {
      auto name = _unique_18.dat.Union_dat.name;
      auto inner_decls = _unique_18.dat.Union_dat.inner_decls;
      fprintf(fptr, "union %s;\n", name);
      break;}
    case c_decl::Enum : {
      auto name = _unique_18.dat.Enum_dat.name;
      auto values = _unique_18.dat.Enum_dat.values;
      fprintf(fptr, "enum %s;\n", name);
      break;}
    default:
      printf("error: no valid match branch at line %d of file %s", __LINE__, __FILE__);
      exit(EXIT_FAILURE);
    }
  }
};
struct switch_branch {
  const char* matched_val;
  c_instrlist instrs;
  void print_to_file(FILE* fptr){
    print_ident(fptr);
    fprintf(fptr, "case %s: {", matched_val);
    add_ident(1);
    int i = 0;
    while ((i) < ((instrs).len())) {
      print_c_instr_to_file(fptr, (instrs).ith(i));
      i = (i) + (1);
    }
    add_ident(-(1));
    print_ident(fptr);
    fprintf(fptr, "}\n");
  }
};
struct c_instr {
  enum { Decl, Return, Set, If, While, Switch, Fcall } kind;
  union {
    struct {
      c_decl d;
    } Decl_dat;
    struct {
      c_expr* e;
    } Return_dat;
    struct {
      c_expr l;
      c_expr r;
    } Set_dat;
    struct {
      c_expr b;
      c_instrlist truebrc;
      c_instrlist falsebrc;
    } If_dat;
    struct {
      c_expr b;
      c_instrlist loop;
    } While_dat;
    struct {
      c_expr e;
      switch_branch_list branches;
    } Switch_dat;
    struct {
      c_expr call;
    } Fcall_dat;
   } dat;
  void print_to_file(FILE* fptr, bool start_spaces = true){
    if (start_spaces) {
      print_ident(fptr);
    }
    auto _unique_19 = *(this);
    switch (_unique_19.kind) {
    case c_instr::Decl : {
      auto d = _unique_19.dat.Decl_dat.d;
      (d).print_to_file(fptr);
      break;}
    case c_instr::Return : {
      auto e = _unique_19.dat.Return_dat.e;
      fprintf(fptr, "return ");
      if (e) {
        (e)->print_to_file(fptr);
      }
      fprintf(fptr, ";\n");
      break;}
    case c_instr::Set : {
      auto l = _unique_19.dat.Set_dat.l;
      auto r = _unique_19.dat.Set_dat.r;
      (l).print_to_file(fptr);
      fprintf(fptr, " = ");
      (r).print_to_file(fptr);
      fprintf(fptr, ";\n");
      break;}
    case c_instr::If : {
      auto b = _unique_19.dat.If_dat.b;
      auto truebrc = _unique_19.dat.If_dat.truebrc;
      auto falsebrc = _unique_19.dat.If_dat.falsebrc;
      fprintf(fptr, "if (");
      (b).print_to_file(fptr);
      fprintf(fptr, ") {\n");
      add_ident(1);
      int i = 0;
      while ((i) < ((truebrc).len())) {
        ((truebrc).ith(i))->print_to_file(fptr);
        i = (i) + (1);
      }
      add_ident(-(1));
      print_ident(fptr);
      if (((falsebrc).len()) == (1)) {
        fprintf(fptr, "} else ");
        ((falsebrc).ith(0))->print_to_file(fptr, false);
      } else
      if (((falsebrc).len()) > (1)) {
        fprintf(fptr, "} else {\n");
        add_ident(1);
        i = 0;
        while ((i) < ((falsebrc).len())) {
          ((falsebrc).ith(i))->print_to_file(fptr);
          i = (i) + (1);
        }
        add_ident(-(1));
        print_ident(fptr);
        fprintf(fptr, "}\n");
      } else
      fprintf(fptr, "}\n");
      break;}
    case c_instr::While : {
      auto b = _unique_19.dat.While_dat.b;
      auto loop = _unique_19.dat.While_dat.loop;
      fprintf(fptr, "while (");
      (b).print_to_file(fptr);
      fprintf(fptr, ") {\n");
      add_ident(1);
      int i = 0;
      while ((i) < ((loop).len())) {
        ((loop).ith(i))->print_to_file(fptr);
        i = (i) + (1);
      }
      add_ident(-(1));
      print_ident(fptr);
      fprintf(fptr, "}\n");
      break;}
    case c_instr::Fcall : {
      auto call = _unique_19.dat.Fcall_dat.call;
      (call).print_to_file(fptr);
      fprintf(fptr, ";\n");
      break;}
    case c_instr::Switch : {
      auto e = _unique_19.dat.Switch_dat.e;
      auto branches = _unique_19.dat.Switch_dat.branches;
      fprintf(fptr, "switch (");
      (e).print_to_file(fptr);
      fprintf(fptr, ") {\n");
      add_ident(1);
      int i = 0;
      while ((i) < ((branches).len())) {
        ((branches).ith(i))->print_to_file(fptr);
        i = (i) + (1);
      }
      add_ident(-(1));
      print_ident(fptr);
      fprintf(fptr, "}\n");
      break;}
    default:
      printf("error: no valid match branch at line %d of file %s", __LINE__, __FILE__);
      exit(EXIT_FAILURE);
    }
  }
};
void print_c_instr_to_file(FILE* fptr, c_instr* ist){
  (ist)->print_to_file(fptr);
}
struct c_ast {
  c_decllist decls;
  void print_to_file(FILE* fptr){
    int i = 0;
    while ((i) < ((decls).len())) {
      ((decls).ith(i))->print_prototype_to_file(fptr);
      i = (i) + (1);
    }
    i = 0;
    while ((i) < ((decls).len())) {
      ((decls).ith(i))->print_to_file(fptr);
      i = (i) + (1);
    }
  }
};
c_typ parsing_typ_to_c_typ(parsing_typ t, strstrmap* env){
  auto _unique_20 = t;
  switch (_unique_20.kind) {
  case parsing_typ::Tvoid : {
    return (c_typ){.kind=c_typ::Tvoid};
   break;}
  case parsing_typ::Tchar : {
    return (c_typ){.kind=c_typ::Tchar};
   break;}
  case parsing_typ::Tbool : {
    return (c_typ){.kind=c_typ::Tbool};
   break;}
  case parsing_typ::Tint : {
    return (c_typ){.kind=c_typ::Tint};
   break;}
  case parsing_typ::Tident : {
   auto name = _unique_20.dat.Tident_dat.name;
    return (c_typ){.kind=c_typ::Tident, .dat={.Tident_dat={.name=name}}};
   break;}
  case parsing_typ::Tptr : {
   auto t = _unique_20.dat.Tptr_dat.t;
    c_typ* t2 = (c_typ*)malloc(sizeof(c_typ));
    *(t2) = parsing_typ_to_c_typ(*(t), env);
    if (1) {
      c_typ* t = t2;
      return (c_typ){.kind=c_typ::Tptr, .dat={.Tptr_dat={.t=t}}};
    }
   break;}
  case parsing_typ::Tfunptr : {
   auto ret_t = _unique_20.dat.Tfunptr_dat.ret_t;
   auto args_t = _unique_20.dat.Tfunptr_dat.args_t;
    c_typ* fret_t = (c_typ*)malloc(sizeof(c_typ));
    *(fret_t) = parsing_typ_to_c_typ(*(ret_t), env);
    c_typlist fargs_t;
    (fargs_t).init();
    int i = 0;
    while ((i) < ((args_t).len())) {
      c_typ* tmp = (c_typ*)malloc(sizeof(c_typ));
      *(tmp) = parsing_typ_to_c_typ(*((args_t).ith(i)), env);
      (fargs_t).append(tmp);
      i = (i) + (1);
    }
    if (1) {
      c_typ* ret_t = fret_t;
      c_typlist args_t = fargs_t;
      return (c_typ){.kind=c_typ::Tfunptr, .dat={.Tfunptr_dat={.ret_t=ret_t, .args_t=args_t}}};
    }
   break;}
  case parsing_typ::Typeof : {
   auto e = _unique_20.dat.Typeof_dat.e;
    printf("typeof unsupported\n");
    exit(EXIT_FAILURE);
   break;}
  case parsing_typ::Tconst : {
   auto t = _unique_20.dat.Tconst_dat.t;
    return parsing_typ_to_c_typ(*(t), env);
   break;}
  default:
   printf("error: no valid match branch at line %d of file %s", __LINE__, __FILE__);
   exit(EXIT_FAILURE);
  }
}
void parsing_instr_to_c_instr(parsing_instr ist, c_instrlist* outs, strstrmap* env){
  auto _unique_21 = ist;
  switch (_unique_21.kind) {
  case parsing_instr::Decl : {
   auto d = _unique_21.dat.Decl_dat.d;
    auto _unique_22 = d;
    switch (_unique_22.kind) {
    case parsing_decl::Var : {
      auto t = _unique_22.dat.Var_dat.t;
      auto name = _unique_22.dat.Var_dat.name;
      auto vlue = _unique_22.dat.Var_dat.vlue;
      c_typ t2 = parsing_typ_to_c_typ(t, env);
      c_expr* e2 = nullptr;
      if (vlue) {
        e2 = (c_expr*)malloc(sizeof(c_expr));
        *(e2) = parsing_expr_to_c_expr(*(vlue), outs, env);
      }
      if (1) {
        c_decl d;
        c_typ t = t2;
        c_expr* vlue = e2;
        d = (c_decl){.kind=c_decl::Var, .dat={.Var_dat={.t=t, .name=name, .vlue=vlue}}};
        c_instr* ist = (c_instr*)malloc(sizeof(c_instr));
        *(ist) = (c_instr){.kind=c_instr::Decl, .dat={.Decl_dat={.d=d}}};
        (outs)->append(ist);
      }
      break;}
    default:
      printf("error: no valid match branch at line %d of file %s", __LINE__, __FILE__);
      exit(EXIT_FAILURE);
    }
   break;}
  case parsing_instr::Set : {
   auto l = _unique_21.dat.Set_dat.l;
   auto r = _unique_21.dat.Set_dat.r;
    c_expr l2 = parsing_expr_to_c_expr(l, outs, env);
    c_expr r2 = parsing_expr_to_c_expr(r, outs, env);
    c_instr* ist = (c_instr*)malloc(sizeof(c_instr));
    (outs)->append(ist);
    if (1) {
      c_expr l = l2;
      c_expr r = r2;
      *(ist) = (c_instr){.kind=c_instr::Set, .dat={.Set_dat={.l=l, .r=r}}};
    }
   break;}
  case parsing_instr::Return : {
   auto e = _unique_21.dat.Return_dat.e;
    c_expr* e2 = nullptr;
    if (e) {
      e2 = (c_expr*)malloc(sizeof(c_expr));
      *(e2) = parsing_expr_to_c_expr(*(e), outs, env);
    }
    c_instr* ist = (c_instr*)malloc(sizeof(c_instr));
    (outs)->append(ist);
    if (1) {
      c_expr* e = e2;
      *(ist) = (c_instr){.kind=c_instr::Return, .dat={.Return_dat={.e=e}}};
    }
   break;}
  case parsing_instr::If : {
   auto b = _unique_21.dat.If_dat.b;
   auto truebrc = _unique_21.dat.If_dat.truebrc;
   auto falsebrc = _unique_21.dat.If_dat.falsebrc;
    c_instrlist ctruebrc;
    (ctruebrc).init();
    int i = 0;
    while ((i) < ((truebrc).len())) {
      parsing_instr_to_c_instr(*((truebrc).ith(i)), &(ctruebrc), env);
      i = (i) + (1);
    }
    c_instrlist cfalsebrc;
    (cfalsebrc).init();
    i = 0;
    while ((i) < ((falsebrc).len())) {
      parsing_instr_to_c_instr(*((falsebrc).ith(i)), &(cfalsebrc), env);
      i = (i) + (1);
    }
    c_expr cb = parsing_expr_to_c_expr(b, outs, env);
    if (1) {
      c_expr b = cb;
      c_instrlist truebrc = ctruebrc;
      c_instrlist falsebrc = cfalsebrc;
      c_instr* ist = (c_instr*)malloc(sizeof(c_instr));
      *(ist) = (c_instr){.kind=c_instr::If, .dat={.If_dat={.b=b, .truebrc=truebrc, .falsebrc=falsebrc}}};
      (outs)->append(ist);
    }
   break;}
  case parsing_instr::While : {
   auto b = _unique_21.dat.While_dat.b;
   auto loop = _unique_21.dat.While_dat.loop;
    c_instrlist cloop;
    (cloop).init();
    int i = 0;
    while ((i) < ((loop).len())) {
      parsing_instr_to_c_instr(*((loop).ith(i)), &(cloop), env);
      i = (i) + (1);
    }
    c_expr cb = parsing_expr_to_c_expr(b, outs, env);
    if (1) {
      c_expr b = cb;
      c_instrlist loop = cloop;
      c_instr* ist = (c_instr*)malloc(sizeof(c_instr));
      *(ist) = (c_instr){.kind=c_instr::While, .dat={.While_dat={.b=b, .loop=loop}}};
      (outs)->append(ist);
    }
   break;}
  case parsing_instr::Match : {
   auto t = _unique_21.dat.Match_dat.t;
   auto e = _unique_21.dat.Match_dat.e;
   auto branches = _unique_21.dat.Match_dat.branches;
    c_expr ce = parsing_expr_to_c_expr(e, outs, env);
    switch_branch_list cbranches;
    (cbranches).init();
    printf("TODO: implement match translation\n");
    if (1) {
      c_expr e = ce;
      switch_branch_list branches = cbranches;
      c_instr* ist = (c_instr*)malloc(sizeof(c_instr));
      *(ist) = (c_instr){.kind=c_instr::Switch, .dat={.Switch_dat={.e=e, .branches=branches}}};
      (outs)->append(ist);
    }
   break;}
  case parsing_instr::Fcall : {
   auto call = _unique_21.dat.Fcall_dat.call;
    c_expr ccall = parsing_expr_to_c_expr(call, outs, env);
    if (1) {
      c_expr call = ccall;
      c_instr* ist = (c_instr*)malloc(sizeof(c_instr));
      *(ist) = (c_instr){.kind=c_instr::Fcall, .dat={.Fcall_dat={.call=call}}};
      (outs)->append(ist);
    }
   break;}
  default:
   printf("error: no valid match branch at line %d of file %s", __LINE__, __FILE__);
   exit(EXIT_FAILURE);
  }
}
c_expr parsing_expr_to_c_expr(parsing_expr e, c_instrlist* outs, strstrmap* env){
  auto _unique_23 = e;
  switch (_unique_23.kind) {
  case parsing_expr::Vint : {
   auto i = _unique_23.dat.Vint_dat.i;
    return (c_expr){.kind=c_expr::Vint, .dat={.Vint_dat={.i=i}}};
   break;}
  case parsing_expr::Vstr : {
   auto str = _unique_23.dat.Vstr_dat.str;
    return (c_expr){.kind=c_expr::Vstr, .dat={.Vstr_dat={.str=str}}};
   break;}
  case parsing_expr::Ident : {
   auto str = _unique_23.dat.Ident_dat.str;
    return (c_expr){.kind=c_expr::Ident, .dat={.Ident_dat={.str=str}}};
   break;}
  case parsing_expr::Binop : {
   auto e1 = _unique_23.dat.Binop_dat.e1;
   auto op = _unique_23.dat.Binop_dat.op;
   auto e2 = _unique_23.dat.Binop_dat.e2;
    c_expr* v1 = (c_expr*)malloc(sizeof(c_expr));
    c_expr* v2 = (c_expr*)malloc(sizeof(c_expr));
    *(v1) = parsing_expr_to_c_expr(*(e1), outs, env);
    *(v2) = parsing_expr_to_c_expr(*(e2), outs, env);
    if (1) {
      c_expr* e1 = v1;
      c_expr* e2 = v2;
      return (c_expr){.kind=c_expr::Binop, .dat={.Binop_dat={.e1=e1, .op=op, .e2=e2}}};
    }
   break;}
  case parsing_expr::Unop : {
   auto op = _unique_23.dat.Unop_dat.op;
   auto e = _unique_23.dat.Unop_dat.e;
    c_expr* v = (c_expr*)malloc(sizeof(c_expr));
    *(v) = parsing_expr_to_c_expr(*(e), outs, env);
    if (1) {
      c_expr* e = v;
      return (c_expr){.kind=c_expr::Unop, .dat={.Unop_dat={.op=op, .e=e}}};
    }
   break;}
  case parsing_expr::Field : {
   auto e = _unique_23.dat.Field_dat.e;
   auto field = _unique_23.dat.Field_dat.field;
    c_expr* v = (c_expr*)malloc(sizeof(c_expr));
    *(v) = parsing_expr_to_c_expr(*(e), outs, env);
    if (1) {
      c_expr* e = v;
      return (c_expr){.kind=c_expr::Field, .dat={.Field_dat={.e=e, .field=field}}};
    }
   break;}
  case parsing_expr::Arrow : {
   auto e = _unique_23.dat.Arrow_dat.e;
   auto field = _unique_23.dat.Arrow_dat.field;
    c_expr* v = (c_expr*)malloc(sizeof(c_expr));
    *(v) = parsing_expr_to_c_expr(*(e), outs, env);
    if (1) {
      c_expr* e = v;
      unop op = (unop){.kind=unop::Deref};
      v = (c_expr*)malloc(sizeof(c_expr));
      *(v) = (c_expr){.kind=c_expr::Unop, .dat={.Unop_dat={.op=op, .e=e}}};
    }
    if (1) {
      c_expr* e = v;
      return (c_expr){.kind=c_expr::Field, .dat={.Field_dat={.e=e, .field=field}}};
    }
   break;}
  case parsing_expr::Array : {
   auto arr = _unique_23.dat.Array_dat.arr;
   auto ind = _unique_23.dat.Array_dat.ind;
    c_expr* e1 = (c_expr*)malloc(sizeof(c_expr));
    c_expr* e2 = (c_expr*)malloc(sizeof(c_expr));
    *(e1) = parsing_expr_to_c_expr(*(arr), outs, env);
    *(e2) = parsing_expr_to_c_expr(*(ind), outs, env);
    c_expr* e = (c_expr*)malloc(sizeof(c_expr));
    if (1) {
      binop op = (binop){.kind=binop::Add};
      *(e) = (c_expr){.kind=c_expr::Binop, .dat={.Binop_dat={.e1=e1, .op=op, .e2=e2}}};
    }
    unop op = (unop){.kind=unop::Deref};
    return (c_expr){.kind=c_expr::Unop, .dat={.Unop_dat={.op=op, .e=e}}};
   break;}
  case parsing_expr::Fcall : {
   auto func = _unique_23.dat.Fcall_dat.func;
   auto args = _unique_23.dat.Fcall_dat.args;
    c_expr* cfunc = (c_expr*)malloc(sizeof(c_expr));
    *(cfunc) = parsing_expr_to_c_expr(*(func), outs, env);
    c_exprlist cargs;
    (cargs).init();
    int i = 0;
    while ((i) < ((args).len())) {
      c_expr* tmp = (c_expr*)malloc(sizeof(c_expr));
      *(tmp) = parsing_expr_to_c_expr(*((args).ith(i)), outs, env);
      (cargs).append(tmp);
      i = (i) + (1);
    }
    if (1) {
      c_expr* func = cfunc;
      c_exprlist args = cargs;
      return (c_expr){.kind=c_expr::Fcall, .dat={.Fcall_dat={.func=func, .args=args}}};
    }
   break;}
  case parsing_expr::Typecast : {
   auto e = _unique_23.dat.Typecast_dat.e;
   auto t = _unique_23.dat.Typecast_dat.t;
    c_expr* ce = (c_expr*)malloc(sizeof(c_expr));
    c_typ ct = parsing_typ_to_c_typ(t, env);
    *(ce) = parsing_expr_to_c_expr(*(e), outs, env);
    if (1) {
      c_expr* e = ce;
      c_typ t = ct;
      return (c_expr){.kind=c_expr::Typecast, .dat={.Typecast_dat={.e=e, .t=t}}};
    }
   break;}
  case parsing_expr::IndConstr : {
   auto t = _unique_23.dat.IndConstr_dat.t;
   auto constr = _unique_23.dat.IndConstr_dat.constr;
   auto args = _unique_23.dat.IndConstr_dat.args;
    if (!(outs)) {
      printf("inductive constructor used in toplevel expression\n");
      exit(EXIT_FAILURE);
    }
    char* str = new_unique_name();
    c_typ ct = parsing_typ_to_c_typ(t, env);
    printf("TODO: implement inductive constructor\n");
    c_decl d;
    if (1) {
      c_typ t = ct;
      char* name = str;
      c_expr* vlue = nullptr;
      d = (c_decl){.kind=c_decl::Var, .dat={.Var_dat={.t=t, .name=name, .vlue=vlue}}};
    }
    c_instr* ist = (c_instr*)malloc(sizeof(c_instr));
    *(ist) = (c_instr){.kind=c_instr::Decl, .dat={.Decl_dat={.d=d}}};
    (outs)->append(ist);
    return (c_expr){.kind=c_expr::Ident, .dat={.Ident_dat={.str=str}}};
   break;}
  default:
   printf("error: no valid match branch at line %d of file %s", __LINE__, __FILE__);
   exit(EXIT_FAILURE);
  }
}
void parsing_decl_to_c_decl(parsing_decl t, c_decllist* outdecls, strstrmap* env){
  auto _unique_24 = t;
  switch (_unique_24.kind) {
  case parsing_decl::Var : {
   auto t = _unique_24.dat.Var_dat.t;
   auto name = _unique_24.dat.Var_dat.name;
   auto vlue = _unique_24.dat.Var_dat.vlue;
    c_typ ct = parsing_typ_to_c_typ(t, env);
    c_expr* cvlue = nullptr;
    if (vlue) {
      cvlue = (c_expr*)malloc(sizeof(c_expr));
      *(cvlue) = parsing_expr_to_c_expr(*(vlue), nullptr, env);
    }
    if (1) {
      c_typ t = ct;
      c_expr* vlue = cvlue;
      c_decl* tmp = (c_decl*)malloc(sizeof(c_decl));
      *(tmp) = (c_decl){.kind=c_decl::Var, .dat={.Var_dat={.t=t, .name=name, .vlue=vlue}}};
      (outdecls)->append(tmp);
    }
   break;}
  case parsing_decl::Func : {
   auto name = _unique_24.dat.Func_dat.name;
   auto ret_t = _unique_24.dat.Func_dat.ret_t;
   auto args_decls = _unique_24.dat.Func_dat.args_decls;
   auto instrs = _unique_24.dat.Func_dat.instrs;
    c_typ fret_t = parsing_typ_to_c_typ(ret_t, env);
    c_instrlist ist;
    (ist).init();
    int i = 0;
    while ((i) < ((instrs).len())) {
      parsing_instr_to_c_instr(*((instrs).ith(i)), &(ist), env);
      i = (i) + (1);
    }
    c_decllist fargs_decls;
    (fargs_decls).init();
    i = 0;
    while ((i) < ((args_decls).len())) {
      parsing_decl_to_c_decl(*((args_decls).ith(i)), &(fargs_decls), env);
      i = (i) + (1);
    }
    if (1) {
      c_typ ret_t = fret_t;
      c_decllist args_decls = fargs_decls;
      c_instrlist instrs = ist;
      c_decl* tmp = (c_decl*)malloc(sizeof(c_decl));
      *(tmp) = (c_decl){.kind=c_decl::Func, .dat={.Func_dat={.name=name, .ret_t=ret_t, .args_decls=args_decls, .instrs=instrs}}};
      (outdecls)->append(tmp);
    }
   break;}
  case parsing_decl::Include_C : {
   auto file = _unique_24.dat.Include_C_dat.file;
    c_decl* tmp = (c_decl*)malloc(sizeof(c_decl));
    *(tmp) = (c_decl){.kind=c_decl::Include_C, .dat={.Include_C_dat={.file=file}}};
    (outdecls)->append(tmp);
   break;}
  case parsing_decl::Type : {
   auto name = _unique_24.dat.Type_dat.name;
   auto constrs = _unique_24.dat.Type_dat.constrs;
   auto other_decls = _unique_24.dat.Type_dat.other_decls;
    c_decllist struct_inner_decls;
    (struct_inner_decls).init();
    if ((((constrs).len()) != (1)) || (!(strcmp(((constrs).ith(0))->name, "_")))) {
      string_list values;
      (values).init();
      int i = 0;
      while ((i) < ((constrs).len())) {
        char* tmp = (char*)malloc(((strlen(((constrs).ith(0))->name)) + (strlen(name))) + (2));
        sprintf(tmp, "%s_%s", name, ((constrs).ith(0))->name);
        (values).append(tmp);
        i = (i) + (1);
      }
      char* kind_enum_name = (char*)malloc((strlen(name)) + (6));
      sprintf(kind_enum_name, "%s_kind", name);
      if (1) {
        char* name = kind_enum_name;
        c_decl* tmp = (c_decl*)malloc(sizeof(c_decl));
        *(tmp) = (c_decl){.kind=c_decl::Enum, .dat={.Enum_dat={.name=name, .values=values}}};
        (outdecls)->append(tmp);
      }
      c_typ t;
      if (1) {
        char* name = (char*)malloc((strlen(kind_enum_name)) + (6));
        sprintf(name, "enum %s", kind_enum_name);
        t = (c_typ){.kind=c_typ::Tident, .dat={.Tident_dat={.name=name}}};
      }
      if (1) {
        char* name = "kind";
        c_expr* vlue = nullptr;
        c_decl* tmp = (c_decl*)malloc(sizeof(c_decl));
        *(tmp) = (c_decl){.kind=c_decl::Var, .dat={.Var_dat={.t=t, .name=name, .vlue=vlue}}};
        (struct_inner_decls).append(tmp);
      }
    }
    int i = 0;
    while ((i) < ((other_decls).len())) {
      auto _unique_25 = *((other_decls).ith(i));
      switch (_unique_25.kind) {
      case parsing_decl::Static : {
         auto d = _unique_25.dat.Static_dat.d;
        parsing_decl_to_c_decl(*(d), outdecls, env);
         break;}
      default: {
        parsing_decl_to_c_decl(*((other_decls).ith(i)), &(struct_inner_decls), env);
         break;}
      }
      i = (i) + (1);
    }
    if (1) {
      c_decllist inner_decls = struct_inner_decls;
      c_decl* struct_decl = (c_decl*)malloc(sizeof(c_decl));
      *(struct_decl) = (c_decl){.kind=c_decl::Struct, .dat={.Struct_dat={.name=name, .inner_decls=inner_decls}}};
      (outdecls)->append(struct_decl);
    }
    printf("TODO: finish to implement\n");
   break;}
  case parsing_decl::Templated : {
   break;}
  case parsing_decl::Specialize : {
    printf("TODO: implement specialize\n");
   break;}
  default:
   printf("error: no valid match branch at line %d of file %s", __LINE__, __FILE__);
   exit(EXIT_FAILURE);
  }
}
c_ast parsing_ast_to_c_ast(parsing_ast t){
  c_decllist outdecls;
  strstrmap env;
  (outdecls).init();
  (env).init();
  int i = 0;
  while ((i) < (((t).decls).len())) {
    parsing_decl_to_c_decl(*(((t).decls).ith(i)), &(outdecls), &(env));
    i = (i) + (1);
  }
  c_ast ret;
  (ret).decls = outdecls;
  return ret;
}
int string_list_thingy(string_list* l, char* str){
  int i = string_list_find(*(l), str);
  if ((i) < (0)) {
    (l)->append(str);
    return ((l)->len()) - (1);
  }
  free(str);
  return i;
}
char* copy_string_until_char(const char** str, char c){
  const char* base = *(str);
  while ((*(*(str))) && ((*(*(str))) != (c))) {
    *(str) = (*(str)) + (1);
  }
  int len = (*(str)) - (base);
  char* ret = (char*)malloc((len) + (1));
  ret[len] = 0;
  int i = 0;
  while ((i) < (len)) {
    ret[i] = base[i];
    i = (i) + (1);
  }
  return ret;
}
struct gram_rule_t {
  #define dat_t gram_rule_t*
  #define clist gram_rules
  struct clist {
    struct _clist {
      dat_t dat;
      _clist* next;
    };
    _clist* l;
    void push(dat_t dat){
      _clist* n = (_clist*)malloc(sizeof(_clist));
      (n)->dat = dat;
      (n)->next = l;
      l = n;
    }
    dat_t pop(){
      dat_t ret = (l)->dat;
      _clist* tmp = (l)->next;
      free(l);
      l = tmp;
      return ret;
    }
    void del(){
      while (l) {
        pop();
      }
    }
    int len(){
      int ret = 0;
      _clist* t;
      t = l;
      while (t) {
        ret = (ret) + (1);
        t = (t)->next;
      }
      return ret;
    }
    dat_t* ith_ref(int ind){
      _clist* t = l;
      int i = ind;
      while ((i) > (0)) {
        if (!(t)) {
          printf("out of range in list: index %d while len is %d\n", ind, len());
          exit(-(1));
        }
        t = (t)->next;
        i = (i) - (1);
      }
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      dat_t* ret = &((t)->dat);
      return ret;
    }
    dat_t ith(int i){
      return *(ith_ref(i));
    }
    void reverse(){
      clist rev;
      (rev).init();
      while (l) {
        (rev).push(pop());
      }
      l = (rev).l;
    }
    clist deepcopy(){
      clist ret;
      (ret).init();
      int i = 0;
      while ((i) < (len())) {
        (ret).push(ith(((len()) - (i)) - (1)));
        i = (i) + (1);
      }
      return ret;
    }
    clist tail(){
      clist ret;
      (ret).l = (l)->next;
      return ret;
    }
    void append(dat_t dat){
      if ((l) == (nullptr)) {
        push(dat);
      } else {
        clist tmp = tail();
        (tmp).append(dat);
        (l)->next = (tmp).l;
      }
    }
    void fuse(clist other){
      if ((l) == (nullptr)) {
        l = (other).l;
      } else {
        clist tmp = tail();
        (tmp).fuse(other);
        (l)->next = (tmp).l;
      }
    }
    dat_t remove(int i){
      if ((i) == (0)) {
        return pop();
      } else {
        clist tmp = tail();
        dat_t ret = (tmp).remove((i) - (1));
        (l)->next = (tmp).l;
        return ret;
      }
    }
    void init(){
      l = nullptr;
    }
  };
  #undef dat_t
  #undef clist
  struct gram_symbol_t {
    enum { Term, Exact, NonTerm } kind;
    union {
      struct {
        token tok;
      } Term_dat;
      struct {
        token tok;
      } Exact_dat;
      struct {
        int symb;
      } NonTerm_dat;
     } dat;
    void set_nonterm(int i){
      kind = NonTerm;
      ((dat).NonTerm_dat).symb = i;
    }
    void set_term(token t){
      kind = Term;
      ((dat).Term_dat).tok = t;
    }
    void set_exact(token t){
      kind = Exact;
      ((dat).Term_dat).tok = t;
    }
    bool match_tok(token t){
      if ((kind) == (Exact)) {
        return (t).eq(((dat).Exact_dat).tok);
      } else
      if ((kind) == (Term)) {
        return ((((dat).Exact_dat).tok).kind) == ((t).kind);
      } else
      return false;
    }
    bool includes(gram_symbol_t s){
      if (((kind) == (NonTerm)) || (((s).kind) == (NonTerm))) {
        printf("invalid inclusion test of gram_symbol_t\n");
        exit(EXIT_FAILURE);
      }
      if ((((s).kind) == (Exact)) || ((kind) == (Term))) {
        return match_tok((((s).dat).Exact_dat).tok);
      }
      return false;
    }
    bool eq(gram_symbol_t b){
      if ((kind) != ((b).kind)) {
        return false;
      }
      if ((kind) == (NonTerm)) {
        return (((dat).NonTerm_dat).symb) == ((((b).dat).NonTerm_dat).symb);
      } else
      if ((kind) == (Exact)) {
        return (((dat).Exact_dat).tok).eq((((b).dat).Exact_dat).tok);
      } else
      return ((((dat).Term_dat).tok).kind) == (((((b).dat).Term_dat).tok).kind);
    }
    void print(string_list nonterm_symbs){
      if ((kind) == (Term)) {
        printf("@");
        (((dat).Term_dat).tok).print();
      } else
      if ((kind) == (Exact)) {
        (((dat).Exact_dat).tok).print();
      } else
      printf("$%s", (nonterm_symbs).ith(((dat).NonTerm_dat).symb));
    }
  };
  #define dat_t gram_symbol_t
  #define clist symlist
  struct clist {
    struct _clist {
      dat_t dat;
      _clist* next;
    };
    _clist* l;
    void push(dat_t dat){
      _clist* n = (_clist*)malloc(sizeof(_clist));
      (n)->dat = dat;
      (n)->next = l;
      l = n;
    }
    dat_t pop(){
      dat_t ret = (l)->dat;
      _clist* tmp = (l)->next;
      free(l);
      l = tmp;
      return ret;
    }
    void del(){
      while (l) {
        pop();
      }
    }
    int len(){
      int ret = 0;
      _clist* t;
      t = l;
      while (t) {
        ret = (ret) + (1);
        t = (t)->next;
      }
      return ret;
    }
    dat_t* ith_ref(int ind){
      _clist* t = l;
      int i = ind;
      while ((i) > (0)) {
        if (!(t)) {
          printf("out of range in list: index %d while len is %d\n", ind, len());
          exit(-(1));
        }
        t = (t)->next;
        i = (i) - (1);
      }
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      dat_t* ret = &((t)->dat);
      return ret;
    }
    dat_t ith(int i){
      return *(ith_ref(i));
    }
    void reverse(){
      clist rev;
      (rev).init();
      while (l) {
        (rev).push(pop());
      }
      l = (rev).l;
    }
    clist deepcopy(){
      clist ret;
      (ret).init();
      int i = 0;
      while ((i) < (len())) {
        (ret).push(ith(((len()) - (i)) - (1)));
        i = (i) + (1);
      }
      return ret;
    }
    clist tail(){
      clist ret;
      (ret).l = (l)->next;
      return ret;
    }
    void append(dat_t dat){
      if ((l) == (nullptr)) {
        push(dat);
      } else {
        clist tmp = tail();
        (tmp).append(dat);
        (l)->next = (tmp).l;
      }
    }
    void fuse(clist other){
      if ((l) == (nullptr)) {
        l = (other).l;
      } else {
        clist tmp = tail();
        (tmp).fuse(other);
        (l)->next = (tmp).l;
      }
    }
    dat_t remove(int i){
      if ((i) == (0)) {
        return pop();
      } else {
        clist tmp = tail();
        dat_t ret = (tmp).remove((i) - (1));
        (l)->next = (tmp).l;
        return ret;
      }
    }
    void init(){
      l = nullptr;
    }
  };
  #undef dat_t
  #undef clist
  struct parsing_table {
    struct sym_rule_pair {
      gram_symbol_t s;
      gram_rule_t* r;
    };
    #define dat_t sym_rule_pair
    #define clist pairlist
    struct clist {
      struct _clist {
        dat_t dat;
        _clist* next;
      };
      _clist* l;
      void push(dat_t dat){
        _clist* n = (_clist*)malloc(sizeof(_clist));
        (n)->dat = dat;
        (n)->next = l;
        l = n;
      }
      dat_t pop(){
        dat_t ret = (l)->dat;
        _clist* tmp = (l)->next;
        free(l);
        l = tmp;
        return ret;
      }
      void del(){
        while (l) {
          pop();
        }
      }
      int len(){
        int ret = 0;
        _clist* t;
        t = l;
        while (t) {
          ret = (ret) + (1);
          t = (t)->next;
        }
        return ret;
      }
      dat_t* ith_ref(int ind){
        _clist* t = l;
        int i = ind;
        while ((i) > (0)) {
          if (!(t)) {
            printf("out of range in list: index %d while len is %d\n", ind, len());
            exit(-(1));
          }
          t = (t)->next;
          i = (i) - (1);
        }
        if (!(t)) {
          printf("out of range in list: index %d while len is %d\n", ind, len());
          exit(-(1));
        }
        dat_t* ret = &((t)->dat);
        return ret;
      }
      dat_t ith(int i){
        return *(ith_ref(i));
      }
      void reverse(){
        clist rev;
        (rev).init();
        while (l) {
          (rev).push(pop());
        }
        l = (rev).l;
      }
      clist deepcopy(){
        clist ret;
        (ret).init();
        int i = 0;
        while ((i) < (len())) {
          (ret).push(ith(((len()) - (i)) - (1)));
          i = (i) + (1);
        }
        return ret;
      }
      clist tail(){
        clist ret;
        (ret).l = (l)->next;
        return ret;
      }
      void append(dat_t dat){
        if ((l) == (nullptr)) {
          push(dat);
        } else {
          clist tmp = tail();
          (tmp).append(dat);
          (l)->next = (tmp).l;
        }
      }
      void fuse(clist other){
        if ((l) == (nullptr)) {
          l = (other).l;
        } else {
          clist tmp = tail();
          (tmp).fuse(other);
          (l)->next = (tmp).l;
        }
      }
      dat_t remove(int i){
        if ((i) == (0)) {
          return pop();
        } else {
          clist tmp = tail();
          dat_t ret = (tmp).remove((i) - (1));
          (l)->next = (tmp).l;
          return ret;
        }
      }
      void init(){
        l = nullptr;
      }
    };
    #undef dat_t
    #undef clist
    pairlist* tables;
    int _n_nonterms;
    void init_empty(int n_nonterms){
      tables = (pairlist*)malloc((sizeof(pairlist)) * (n_nonterms));
      int i = 0;
      while ((i) < (n_nonterms)) {
        (tables[i]).init();
        i = (i) + (1);
      }
      _n_nonterms = n_nonterms;
    }
    void add_entry(gram_symbol_t s, int nonterm, gram_rule_t* r, bool ignore_conflicts, const char* nonterm_name){
      if (((int)(s).kind) == (2)) {
        printf("invalid gram symbol for rule table: it is Nonterminal %s\n", nonterm_name);
        exit(EXIT_FAILURE);
      }
      if (((nonterm) < (0)) || ((nonterm) >= (_n_nonterms))) {
        printf("invalid nonterminal index %d in parsing table\n", nonterm);
        exit(EXIT_FAILURE);
      }
      int i = 0;
      pairlist table;
      table = tables[nonterm];
      while ((i) < ((table).len())) {
        gram_symbol_t s2;
        s2 = ((table).ith(i)).s;
        if (((s2).includes(s)) || ((s).includes(s2))) {
          if (!((r)->eq(*(((table).ith(i)).r)))) {
            string_list empty;
            (empty).init();
            printf("conflicting entry in the parsing table for nonterm $%s and symbol ", nonterm_name);
            (s).print(empty);
            if (ignore_conflicts) {
              printf(", conflict ignored\n");
            } else {
              printf("\n");
              exit(EXIT_FAILURE);
            }
          }
        }
        i = (i) + (1);
      }
      sym_rule_pair pair;
      (pair).s = s;
      (pair).r = r;
      (tables[nonterm]).push(pair);
    }
    gram_rule_t* lookup(token t, int nonterm){
      if (((nonterm) < (0)) || ((nonterm) >= (_n_nonterms))) {
        printf("invalid nonterminal index %d in parsing table\n", nonterm);
        exit(EXIT_FAILURE);
      }
      int i = 0;
      pairlist tab;
      tab = tables[nonterm];
      while ((i) < ((tab).len())) {
        if ((((tab).ith(i)).s).match_tok(t)) {
          return ((tab).ith(i)).r;
        }
        i = (i) + (1);
      }
      return nullptr;
    }
    void del(){
      int i = 0;
      while ((i) < (_n_nonterms)) {
        (tables[i]).del();
        i = (i) + (1);
      }
    }
  };
  symlist pattern;
  int result;
  void* (*result_function)(clist_voidptr);
  void* func_bonus_dat;
  struct parsed_ast {
    enum { Leaf, Node, Unknown } kind;
    union {
      struct {
        token t;
      } Leaf_dat;
      struct {
        clist_voidptr childrens;
        gram_rule_t* origin_rule;
      } Node_dat;
     } dat;
    void init_unknown(){
      kind = Unknown;
    }
    void init_node(gram_rule_t* origin_rule){
      kind = Node;
      ((dat).Node_dat).origin_rule = origin_rule;
      (((dat).Node_dat).childrens).init();
    }
    void init_leaf(token t){
      kind = Leaf;
      ((dat).Leaf_dat).t = t;
    }
    void push_child(parsed_ast* child){
      (((dat).Node_dat).childrens).push(child);
    }
    void append_child(parsed_ast* child){
      (((dat).Node_dat).childrens).append(child);
    }
    void* evaluate_ast(){
      void* ret;
      if ((kind) == (Leaf)) {
        ret = &(((dat).Leaf_dat).t);
        return ret;
      } else
      if ((kind) == (Node)) {
        clist_voidptr args;
        (args).init();
        int i = 0;
        clist_voidptr kids;
        kids = ((dat).Node_dat).childrens;
        while ((i) < ((kids).len())) {
          parsed_ast* child;
          child = (parsed_ast*)(kids).ith(i);
          (args).append((child)->evaluate_ast());
          i = (i) + (1);
        }
        void* tmp = (((dat).Node_dat).origin_rule)->func_bonus_dat;
        (args).append(tmp);
        void* res;
        res = (((dat).Node_dat).origin_rule)->result_function(args);
        (args).del();
        return res;
      } else {
        printf("tried to evaluate unknown ast node\n");
        exit(EXIT_FAILURE);
      }
    }
  };
  struct symbol_dat {
    #define dat_t symbol_dat*
    #define clist symdatptrlist
    struct clist {
      struct _clist {
        dat_t dat;
        _clist* next;
      };
      _clist* l;
      void push(dat_t dat){
        _clist* n = (_clist*)malloc(sizeof(_clist));
        (n)->dat = dat;
        (n)->next = l;
        l = n;
      }
      dat_t pop(){
        dat_t ret = (l)->dat;
        _clist* tmp = (l)->next;
        free(l);
        l = tmp;
        return ret;
      }
      void del(){
        while (l) {
          pop();
        }
      }
      int len(){
        int ret = 0;
        _clist* t;
        t = l;
        while (t) {
          ret = (ret) + (1);
          t = (t)->next;
        }
        return ret;
      }
      dat_t* ith_ref(int ind){
        _clist* t = l;
        int i = ind;
        while ((i) > (0)) {
          if (!(t)) {
            printf("out of range in list: index %d while len is %d\n", ind, len());
            exit(-(1));
          }
          t = (t)->next;
          i = (i) - (1);
        }
        if (!(t)) {
          printf("out of range in list: index %d while len is %d\n", ind, len());
          exit(-(1));
        }
        dat_t* ret = &((t)->dat);
        return ret;
      }
      dat_t ith(int i){
        return *(ith_ref(i));
      }
      void reverse(){
        clist rev;
        (rev).init();
        while (l) {
          (rev).push(pop());
        }
        l = (rev).l;
      }
      clist deepcopy(){
        clist ret;
        (ret).init();
        int i = 0;
        while ((i) < (len())) {
          (ret).push(ith(((len()) - (i)) - (1)));
          i = (i) + (1);
        }
        return ret;
      }
      clist tail(){
        clist ret;
        (ret).l = (l)->next;
        return ret;
      }
      void append(dat_t dat){
        if ((l) == (nullptr)) {
          push(dat);
        } else {
          clist tmp = tail();
          (tmp).append(dat);
          (l)->next = (tmp).l;
        }
      }
      void fuse(clist other){
        if ((l) == (nullptr)) {
          l = (other).l;
        } else {
          clist tmp = tail();
          (tmp).fuse(other);
          (l)->next = (tmp).l;
        }
      }
      dat_t remove(int i){
        if ((i) == (0)) {
          return pop();
        } else {
          clist tmp = tail();
          dat_t ret = (tmp).remove((i) - (1));
          (l)->next = (tmp).l;
          return ret;
        }
      }
      void init(){
        l = nullptr;
      }
    };
    #undef dat_t
    #undef clist
    parsed_ast* ast_loc;
    gram_symbol_t sym;
    void update_tok_ast(token t){
      (ast_loc)->init_leaf(t);
    }
    void init(gram_symbol_t symb, parsed_ast* ast){
      sym = symb;
      ast_loc = ast;
    }
  };
  #define dat_t symbol_dat
  #define clist symdatlist
  struct clist {
    struct _clist {
      dat_t dat;
      _clist* next;
    };
    _clist* l;
    void push(dat_t dat){
      _clist* n = (_clist*)malloc(sizeof(_clist));
      (n)->dat = dat;
      (n)->next = l;
      l = n;
    }
    dat_t pop(){
      dat_t ret = (l)->dat;
      _clist* tmp = (l)->next;
      free(l);
      l = tmp;
      return ret;
    }
    void del(){
      while (l) {
        pop();
      }
    }
    int len(){
      int ret = 0;
      _clist* t;
      t = l;
      while (t) {
        ret = (ret) + (1);
        t = (t)->next;
      }
      return ret;
    }
    dat_t* ith_ref(int ind){
      _clist* t = l;
      int i = ind;
      while ((i) > (0)) {
        if (!(t)) {
          printf("out of range in list: index %d while len is %d\n", ind, len());
          exit(-(1));
        }
        t = (t)->next;
        i = (i) - (1);
      }
      if (!(t)) {
        printf("out of range in list: index %d while len is %d\n", ind, len());
        exit(-(1));
      }
      dat_t* ret = &((t)->dat);
      return ret;
    }
    dat_t ith(int i){
      return *(ith_ref(i));
    }
    void reverse(){
      clist rev;
      (rev).init();
      while (l) {
        (rev).push(pop());
      }
      l = (rev).l;
    }
    clist deepcopy(){
      clist ret;
      (ret).init();
      int i = 0;
      while ((i) < (len())) {
        (ret).push(ith(((len()) - (i)) - (1)));
        i = (i) + (1);
      }
      return ret;
    }
    clist tail(){
      clist ret;
      (ret).l = (l)->next;
      return ret;
    }
    void append(dat_t dat){
      if ((l) == (nullptr)) {
        push(dat);
      } else {
        clist tmp = tail();
        (tmp).append(dat);
        (l)->next = (tmp).l;
      }
    }
    void fuse(clist other){
      if ((l) == (nullptr)) {
        l = (other).l;
      } else {
        clist tmp = tail();
        (tmp).fuse(other);
        (l)->next = (tmp).l;
      }
    }
    dat_t remove(int i){
      if ((i) == (0)) {
        return pop();
      } else {
        clist tmp = tail();
        dat_t ret = (tmp).remove((i) - (1));
        (l)->next = (tmp).l;
        return ret;
      }
    }
    void init(){
      l = nullptr;
    }
  };
  #undef dat_t
  #undef clist
  void init(int rule_result, void* (*rule_result_function)(clist_voidptr)){
    result = rule_result;
    result_function = rule_result_function;
    func_bonus_dat = nullptr;
    (pattern).init();
  }
  void init_bonus_func_data(int rule_result, void* (*rule_result_function)(clist_voidptr), void* result_func_bonus_dat){
    init(rule_result, rule_result_function);
    func_bonus_dat = result_func_bonus_dat;
  }
  void del(){
    (pattern).del();
  }
  bool eq(gram_rule_t r){
    if ((result) != ((r).result)) {
      return false;
    }
    if (((pattern).len()) != (((r).pattern).len())) {
      return false;
    }
    int i = 0;
    while ((i) < ((pattern).len())) {
      gram_symbol_t s1;
      gram_symbol_t s2;
      s1 = (pattern).ith(i);
      s2 = ((r).pattern).ith(i);
      if (!((s1).eq(s2))) {
        return false;
      }
      i = (i) + (1);
    }
    if ((result_function) != ((r).result_function)) {
      printf("WARNING: identical rules with different result functions, assuming they are identical\n");
      exit(EXIT_FAILURE);
      return false;
    }
    if ((func_bonus_dat) != ((r).func_bonus_dat)) {
      printf("WARNING: identical rules with different bonus dat, assuming they are identical\n");
      exit(EXIT_FAILURE);
      return false;
    }
    return true;
  }
  void add_nonterm(int nt){
    gram_symbol_t sym;
    (sym).set_nonterm(nt);
    (pattern).push(sym);
  }
  void add_term(const char* str){
    toklist l;
    l = lex_string(str);
    while ((l).len()) {
      gram_symbol_t sym;
      (sym).set_term((l).pop());
      (pattern).push(sym);
    }
  }
  void add_exact(const char* str){
    toklist l;
    l = lex_string(str);
    while ((l).len()) {
      gram_symbol_t sym;
      (sym).set_exact((l).pop());
      (pattern).push(sym);
    }
  }
  void print(string_list nonterm_symbs){
    printf("$%s -> ", (nonterm_symbs).ith(result));
    int i = 0;
    while ((i) < ((pattern).len())) {
      if (i) {
        printf(" ");
      }
      ((pattern).ith((((pattern).len()) - (i)) - (1))).print(nonterm_symbs);
      i = (i) + (1);
    }
    printf("\n");
  }
  #define dat_t gram_symbol_t
  #define comparable_ptr term_ptr
  struct comparable_ptr {
    dat_t* ptr;
    void init_null(){
      ptr = nullptr;
    }
    void init_ptr(dat_t* p){
      ptr = p;
    }
    bool eq(comparable_ptr p2){
      if ((!(ptr)) || (!((p2).ptr))) {
        return (ptr) == ((p2).ptr);
      }
      return (ptr)->eq(*((p2).ptr));
    }
  };
  #undef dat_t
  #undef comparable_ptr
  #define set_dat_t term_ptr
  #define set term_set
  struct set {
    #define dat_t set_dat_t
    #define clist datlist
    struct clist {
      struct _clist {
        dat_t dat;
        _clist* next;
      };
      _clist* l;
      void push(dat_t dat){
        _clist* n = (_clist*)malloc(sizeof(_clist));
        (n)->dat = dat;
        (n)->next = l;
        l = n;
      }
      dat_t pop(){
        dat_t ret = (l)->dat;
        _clist* tmp = (l)->next;
        free(l);
        l = tmp;
        return ret;
      }
      void del(){
        while (l) {
          pop();
        }
      }
      int len(){
        int ret = 0;
        _clist* t;
        t = l;
        while (t) {
          ret = (ret) + (1);
          t = (t)->next;
        }
        return ret;
      }
      dat_t* ith_ref(int ind){
        _clist* t = l;
        int i = ind;
        while ((i) > (0)) {
          if (!(t)) {
            printf("out of range in list: index %d while len is %d\n", ind, len());
            exit(-(1));
          }
          t = (t)->next;
          i = (i) - (1);
        }
        if (!(t)) {
          printf("out of range in list: index %d while len is %d\n", ind, len());
          exit(-(1));
        }
        dat_t* ret = &((t)->dat);
        return ret;
      }
      dat_t ith(int i){
        return *(ith_ref(i));
      }
      void reverse(){
        clist rev;
        (rev).init();
        while (l) {
          (rev).push(pop());
        }
        l = (rev).l;
      }
      clist deepcopy(){
        clist ret;
        (ret).init();
        int i = 0;
        while ((i) < (len())) {
          (ret).push(ith(((len()) - (i)) - (1)));
          i = (i) + (1);
        }
        return ret;
      }
      clist tail(){
        clist ret;
        (ret).l = (l)->next;
        return ret;
      }
      void append(dat_t dat){
        if ((l) == (nullptr)) {
          push(dat);
        } else {
          clist tmp = tail();
          (tmp).append(dat);
          (l)->next = (tmp).l;
        }
      }
      void fuse(clist other){
        if ((l) == (nullptr)) {
          l = (other).l;
        } else {
          clist tmp = tail();
          (tmp).fuse(other);
          (l)->next = (tmp).l;
        }
      }
      dat_t remove(int i){
        if ((i) == (0)) {
          return pop();
        } else {
          clist tmp = tail();
          dat_t ret = (tmp).remove((i) - (1));
          (l)->next = (tmp).l;
          return ret;
        }
      }
      void init(){
        l = nullptr;
      }
    };
    #undef dat_t
    #undef clist
    datlist elts;
    void init(){
      (elts).init();
    }
    void del(){
      (elts).del();
    }
    bool contains(set_dat_t s){
      int i = 0;
      while ((i) < ((elts).len())) {
        if ((s).eq((elts).ith(i))) {
          return true;
        }
        i = (i) + (1);
      }
      return false;
    }
    bool remove(set_dat_t s){
      int i = 0;
      while ((i) < ((elts).len())) {
        if ((s).eq((elts).ith(i))) {
          (elts).remove(i);
          return true;
        }
        i = (i) + (1);
      }
      return false;
    }
    bool add(set_dat_t s){
      if (!(contains(s))) {
        (elts).push(s);
        return true;
      }
      return false;
    }
    bool union_with(set other){
      bool ret = false;
      int i = 0;
      while ((i) < (((other).elts).len())) {
        ret = (add(((other).elts).ith(i))) || (ret);
        i = (i) + (1);
      }
      return ret;
    }
    bool test_intersect(set other){
      int i = 0;
      while ((i) < ((elts).len())) {
        if ((other).contains((elts).ith(i))) {
          return true;
        }
        i = (i) + (1);
      }
      return false;
    }
  };
  #undef set_dat_t
  #undef set
  static
  term_set* compute_first_sets(gram_rules rules, string_list nonterm_symbs, bool only_direct_first = false){
    term_set* ret;
    ret = (term_set*)malloc((sizeof(term_set)) * (((nonterm_symbs).len()) + ((rules).len())));
    term_set* Fi = ret;
    term_set* FiRules = (ret) + ((nonterm_symbs).len());
    term_ptr tmp_ptr;
    term_ptr epsilon;
    (tmp_ptr).init_null();
    (epsilon).init_null();
    int i = 0;
    while ((i) < ((nonterm_symbs).len())) {
      (Fi[i]).init();
      i = (i) + (1);
    }
    i = 0;
    while ((i) < ((rules).len())) {
      (FiRules[i]).init();
      i = (i) + (1);
    }
    bool not_finished = true;
    while (not_finished) {
      not_finished = false;
      i = 0;
      while ((i) < ((rules).len())) {
        gram_rule_t* rule = (rules).ith(i);
        term_set* cFi = (Fi) + ((rule)->result);
        term_set addFi;
        (addFi).init();
        int j = (((rule)->pattern).len()) - (1);
        while ((0) <= (j)) {
          gram_symbol_t* sy = ((rule)->pattern).ith_ref(j);
          if (((int)(sy)->kind) != (2)) {
            (tmp_ptr).init_ptr(sy);
            (addFi).add(tmp_ptr);
            j = -(2);
          } else
          if (!(only_direct_first)) {
            term_set* oFi = (Fi) + ((((sy)->dat).NonTerm_dat).symb);
            if ((oFi)->contains(epsilon)) {
              (tmp_ptr).init_null();
              (oFi)->remove(epsilon);
              (addFi).union_with(*(oFi));
              (oFi)->add(epsilon);
            } else {
              (addFi).union_with(*(oFi));
              j = -(2);
            }
          } else
          j = -(2);
          j = (j) - (1);
        }
        if ((j) == (-(1))) {
          (addFi).add(epsilon);
        }
        (FiRules[i]).del();
        FiRules[i] = addFi;
        not_finished = ((cFi)->union_with(addFi)) || (not_finished);
        i = (i) + (1);
      }
    }
    return ret;
  }
  static
  parsing_table make_parsing_table(gram_rules rules, string_list nonterm_symbs, int goal_nonterm, gram_symbol_t stop_symbol, bool ignore_conflicts){
    printf("making parsing table for %d rules\n", (rules).len());
    term_set* Fi = compute_first_sets(rules, nonterm_symbs);
    term_set* FiRules = (Fi) + ((nonterm_symbs).len());
    term_ptr tmp_ptr;
    term_ptr epsilon;
    (tmp_ptr).init_null();
    (epsilon).init_null();
    term_set* Fo = (term_set*)malloc((sizeof(term_set)) * ((nonterm_symbs).len()));
    int i = 0;
    while ((i) < ((nonterm_symbs).len())) {
      (Fo[i]).init();
      i = (i) + (1);
    }
    (tmp_ptr).init_ptr(&(stop_symbol));
    (Fo[goal_nonterm]).add(tmp_ptr);
    bool not_finished = true;
    while (not_finished) {
      not_finished = false;
      i = 0;
      while ((i) < ((rules).len())) {
        gram_rule_t* rule = (rules).ith(i);
        term_set* cFo = (Fo) + ((rule)->result);
        term_set wFi;
        (wFi).init();
        (wFi).add(epsilon);
        int j = 0;
        while ((j) < (((rule)->pattern).len())) {
          gram_symbol_t* sy = ((rule)->pattern).ith_ref(j);
          if (((int)(sy)->kind) != (2)) {
            (wFi).del();
            (wFi).init();
            (tmp_ptr).init_ptr(sy);
            (wFi).add(tmp_ptr);
          } else {
            term_set* oFo = (Fo) + ((((sy)->dat).NonTerm_dat).symb);
            if ((wFi).contains(epsilon)) {
              not_finished = ((oFo)->union_with(*(cFo))) || (not_finished);
            }
            not_finished = ((oFo)->union_with(wFi)) || (not_finished);
            term_set* oFi = (Fi) + ((((sy)->dat).NonTerm_dat).symb);
            if ((oFi)->contains(epsilon)) {
              (oFi)->remove(epsilon);
              (wFi).union_with(*(oFi));
              (oFi)->add(epsilon);
            } else {
              (wFi).del();
              (wFi).init();
              (wFi).union_with(*(oFi));
            }
          }
          j = (j) + (1);
        }
        i = (i) + (1);
      }
    }
    parsing_table ret;
    (ret).init_empty((nonterm_symbs).len());
    i = 0;
    while ((i) < ((nonterm_symbs).len())) {
      term_set cFo = Fo[i];
      (cFo).remove(epsilon);
      int j = 0;
      while ((j) < ((rules).len())) {
        if ((((rules).ith(j))->result) == (i)) {
          term_set cFi = FiRules[j];
          term_set tmp;
          (tmp).init();
          (tmp).union_with(cFi);
          (tmp).remove(epsilon);
          if ((cFi).contains(epsilon)) {
            (tmp).union_with(cFo);
          }
          int k = 0;
          while ((k) < (((tmp).elts).len())) {
            gram_symbol_t* s = (((tmp).elts).ith(k)).ptr;
            (ret).add_entry(*(s), i, (rules).ith(j), ignore_conflicts, (nonterm_symbs).ith(i));
            k = (k) + (1);
          }
        }
        j = (j) + (1);
      }
      (cFo).del();
      (Fi[i]).del();
      i = (i) + (1);
    }
    i = 0;
    while ((i) < ((rules).len())) {
      (FiRules[i]).del();
      i = (i) + (1);
    }
    free(Fi);
    free(Fo);
    return ret;
  }
  static
  void* parse_with_rules(toklist* l, int goal_nonterm, gram_symbol_t stop_symbol, string_list nonterm_symbs, parsing_table table){
    if (((int)(stop_symbol).kind) == (2)) {
      printf("invalid stop symbol: it is Nonterminal\n");
      exit(EXIT_FAILURE);
    }
    symdatlist stack;
    parsed_ast ast;
    (stack).init();
    (ast).init_unknown();
    gram_symbol_t sym_tmp;
    (sym_tmp).set_nonterm(goal_nonterm);
    symbol_dat sym_dat_tmp;
    (sym_dat_tmp).init(sym_tmp, &(ast));
    (stack).push(sym_dat_tmp);
    token stop_token;
    if (((int)(stop_symbol).kind) == (1)) {
      stop_token = (((stop_symbol).dat).Exact_dat).tok;
    } else
    stop_token = (((stop_symbol).dat).Term_dat).tok;
    while (((stack).len()) > (0)) {
      symbol_dat stacktop;
      stacktop = (stack).pop();
      token inptop;
      if (((l)->len()) && (!((stop_symbol).match_tok((l)->ith(0))))) {
        inptop = (l)->ith(0);
      } else
      inptop = stop_token;
      if (((int)((stacktop).sym).kind) != (2)) {
        if (!(((stacktop).sym).match_tok(inptop))) {
          printf("failed to parse: got token ");
          (inptop).print();
          printf(" but expected ");
          ((stacktop).sym).print(nonterm_symbs);
          printf(" in file %s, line %d, column %d\n", (inptop).file, (inptop).line, (inptop).column);
          exit(EXIT_FAILURE);
        }
        (stacktop).update_tok_ast(inptop);
        *(l) = (l)->tail();
      } else {
        int nt = ((((stacktop).sym).dat).NonTerm_dat).symb;
        gram_rule_t* rule = (table).lookup(inptop, nt);
        if ((rule) == (nullptr)) {
          printf("failed to parse: no rule found for nonterminal $%s with token ", (nonterm_symbs).ith(nt));
          (inptop).print();
          printf(" in file %s, line %d, column %d\n", (inptop).file, (inptop).line, (inptop).column);
          exit(EXIT_FAILURE);
        }
        parsed_ast* ast_loc = (stacktop).ast_loc;
        (ast_loc)->init_node(rule);
        int i = 0;
        while ((i) < (((rule)->pattern).len())) {
          parsed_ast* child_ast = (parsed_ast*)malloc(sizeof(parsed_ast));
          (child_ast)->init_unknown();
          (ast_loc)->push_child(child_ast);
          symbol_dat sym_dat;
          (sym_dat).init(((rule)->pattern).ith(i), child_ast);
          (stack).push(sym_dat);
          i = (i) + (1);
        }
      }
    }
    return (ast).evaluate_ast();
  }
  static
  void* _gram_rule_ret_lrec_elim_notail(clist_voidptr l){
    return nullptr;
  }
  static
  void* _gram_rule_ret_lrec_elim_lrec(clist_voidptr l){
    void** tmp = (void**)(l).remove(((l).len()) - (1));
    void* old_res_func = tmp[0];
    void* old_bonus_dat = tmp[1];
    void* tail_dat = (l).remove(((l).len()) - (1));
    clist_voidptr* lcopy = (clist_voidptr*)malloc(sizeof(clist_voidptr));
    (lcopy)->init();
    int i = 0;
    while ((i) < ((l).len())) {
      (lcopy)->append((l).ith(i));
      i = (i) + (1);
    }
    (lcopy)->append(old_bonus_dat);
    (lcopy)->append(old_res_func);
    (lcopy)->append(tail_dat);
    void* ret = lcopy;
    return ret;
  }
  static
  void* _gram_rule_ret_lrec_elim_nlrec_closure(void* prev_out, clist_voidptr* tail_dat){
    if (!(tail_dat)) {
      return prev_out;
    }
    void* other_tail_dat = (tail_dat)->remove(((tail_dat)->len()) - (1));
    void* (*old_res_func)(clist_voidptr) = (void* (*)(clist_voidptr))(tail_dat)->remove(((tail_dat)->len()) - (1));
    void* old_bonus_dat = (tail_dat)->remove(((tail_dat)->len()) - (1));
    (tail_dat)->append(old_bonus_dat);
    (tail_dat)->push(prev_out);
    void* combined_out = old_res_func(*(tail_dat));
    void* ret = _gram_rule_ret_lrec_elim_nlrec_closure(combined_out, (clist_voidptr*)other_tail_dat);
    free(tail_dat);
    return ret;
  }
  static
  void* _gram_rule_ret_lrec_elim_nlrec(clist_voidptr l){
    clist_voidptr lcopy;
    (lcopy).init();
    int i = 0;
    while ((i) < ((l).len())) {
      (lcopy).append((l).ith(i));
      i = (i) + (1);
    }
    void** tmp = (void**)(lcopy).remove(((lcopy).len()) - (1));
    clist_voidptr* tail_dat = (clist_voidptr*)(lcopy).remove(((lcopy).len()) - (1));
    void* (*old_res_func)(clist_voidptr) = (void* (*)(clist_voidptr))tmp[0];
    void* old_bonus_dat = tmp[1];
    (lcopy).append(old_bonus_dat);
    void* normal_output = old_res_func(lcopy);
    (lcopy).del();
    void* ret = _gram_rule_ret_lrec_elim_nlrec_closure(normal_output, tail_dat);
    return ret;
  }
  static
  void* _gram_rule_ret_lrec_any_uninline(clist_voidptr l){
    void** tmp = (void**)(l).remove(((l).len()) - (1));
    void* (*old_res_func1)(clist_voidptr) = (void* (*)(clist_voidptr))tmp[0];
    void* old_bonus_dat1 = tmp[1];
    void* (*old_res_func2)(clist_voidptr) = (void* (*)(clist_voidptr))tmp[2];
    void* old_bonus_dat2 = tmp[3];
    int* old1_len = (int*)tmp[4];
    clist_voidptr lcopy1;
    (lcopy1).init();
    clist_voidptr lcopy2;
    (lcopy2).init();
    int i = 0;
    while ((i) < (*(old1_len))) {
      (lcopy1).append((l).ith(i));
      i = (i) + (1);
    }
    while ((i) < ((l).len())) {
      (lcopy2).append((l).ith(i));
      i = (i) + (1);
    }
    (lcopy1).append(old_bonus_dat1);
    void* res1 = old_res_func1(lcopy1);
    (lcopy1).del();
    (lcopy2).push(res1);
    (lcopy2).append(old_bonus_dat2);
    res1 = old_res_func2(lcopy2);
    (lcopy2).del();
    return res1;
  }
  static
  void* _gram_rule_ret_factor_accu(clist_voidptr l){
    clist_voidptr* lcopy = (clist_voidptr*)malloc(sizeof(clist_voidptr));
    *(lcopy) = (l).deepcopy();
    return lcopy;
  }
  static
  void* _gram_rule_ret_factor_join(clist_voidptr l){
    if ((l).remove(((l).len()) - (1))) {
      printf("Impossible error: join bonus data not null\n");
      exit(EXIT_FAILURE);
    }
    clist_voidptr* acc = (clist_voidptr*)(l).remove(((l).len()) - (1));
    while ((acc)->len()) {
      (l).append((acc)->pop());
    }
    free(acc);
    void** tmp = (void**)(l).remove(((l).len()) - (1));
    void* (*old_res_func)(clist_voidptr) = (void* (*)(clist_voidptr))tmp[0];
    void* old_bonus_dat = tmp[1];
    (l).append(old_bonus_dat);
    void* ret = old_res_func(l);
    return ret;
  }
  static
  void remove_direct_left_recursion(gram_rules* rules, string_list* nonterm_symbs){
    int i = 0;
    int ntlen = (nonterm_symbs)->len();
    gram_rules new_rules;
    (new_rules).init();
    while ((i) < (ntlen)) {
      gram_rules lrec_rules;
      gram_rules nlrec_rules;
      (lrec_rules).init();
      (nlrec_rules).init();
      int j = 0;
      while ((j) < ((rules)->len())) {
        gram_rule_t* rule = (rules)->ith(j);
        if (((rule)->result) == (i)) {
          if (((rule)->pattern).len()) {
            gram_symbol_t first_sym = ((rule)->pattern).ith((((rule)->pattern).len()) - (1));
            if ((((int)(first_sym).kind) == (2)) && (((((first_sym).dat).NonTerm_dat).symb) == ((rule)->result))) {
              if ((((rule)->pattern).len()) == (1)) {
                (rule)->del();
                free(rule);
              } else
              (lrec_rules).append(rule);
            } else
            (nlrec_rules).append(rule);
          } else
          (nlrec_rules).append(rule);
        }
        j = (j) + (1);
      }
      if ((lrec_rules).len()) {
        char* new_nonterm_str = (char*)malloc(((strlen((nonterm_symbs)->ith(i))) + (1)) + (50));
        sprintf(new_nonterm_str, "tail%x_%s", (nonterm_symbs)->len(), (nonterm_symbs)->ith(i));
        int new_nonterm = string_list_thingy(nonterm_symbs, new_nonterm_str);
        if (((new_nonterm) + (1)) != ((nonterm_symbs)->len())) {
          printf("name conflict!!!\n");
          exit(EXIT_FAILURE);
        }
        gram_symbol_t new_sym;
        (new_sym).set_nonterm(new_nonterm);
        j = 0;
        while ((j) < ((nlrec_rules).len())) {
          gram_rule_t* rule = (nlrec_rules).ith(j);
          (rule)->add_nonterm(new_nonterm);
          void** tmp = (void**)malloc((sizeof(*(tmp))) * (2));
          tmp[0] = (void*)(rule)->result_function;
          tmp[1] = (rule)->func_bonus_dat;
          (rule)->func_bonus_dat = (void*)tmp;
          (rule)->result_function = _gram_rule_ret_lrec_elim_nlrec;
          j = (j) + (1);
        }
        j = 0;
        while ((j) < ((lrec_rules).len())) {
          gram_rule_t* rule = (lrec_rules).ith(j);
          ((rule)->pattern).remove((((rule)->pattern).len()) - (1));
          (rule)->add_nonterm(new_nonterm);
          void** tmp = (void**)malloc((sizeof(*(tmp))) * (2));
          tmp[0] = (void*)(rule)->result_function;
          tmp[1] = (rule)->func_bonus_dat;
          (rule)->func_bonus_dat = (void*)tmp;
          (rule)->result = new_nonterm;
          (rule)->result_function = _gram_rule_ret_lrec_elim_lrec;
          j = (j) + (1);
        }
        gram_rule_t* epsrule = (gram_rule_t*)malloc(sizeof(gram_rule_t));
        (epsrule)->init(new_nonterm, _gram_rule_ret_lrec_elim_notail);
        (lrec_rules).append(epsrule);
      }
      while ((nlrec_rules).len()) {
        (new_rules).append((nlrec_rules).pop());
      }
      while ((lrec_rules).len()) {
        (new_rules).append((lrec_rules).pop());
      }
      i = (i) + (1);
    }
    (rules)->del();
    *(rules) = new_rules;
  }
  static
  void inline_rule(gram_rule_t* rule1, gram_rule_t* rule2){
    gram_symbol_t first_sym = ((rule2)->pattern).ith((((rule2)->pattern).len()) - (1));
    if ((((int)(first_sym).kind) != (2)) || (((((first_sym).dat).NonTerm_dat).symb) != ((rule1)->result))) {
      printf("incompatible rules for inlining\n");
      exit(EXIT_FAILURE);
    }
    ((rule2)->pattern).remove((((rule2)->pattern).len()) - (1));
    void** tmp = (void**)malloc((sizeof(*(tmp))) * (5));
    tmp[0] = (void*)(rule1)->result_function;
    tmp[1] = (void*)(rule1)->func_bonus_dat;
    tmp[2] = (void*)(rule2)->result_function;
    tmp[3] = (void*)(rule2)->func_bonus_dat;
    int* tmpint = (int*)malloc(sizeof(*(tmpint)));
    *(tmpint) = ((rule1)->pattern).len();
    tmp[4] = (void*)tmpint;
    (rule2)->result_function = _gram_rule_ret_lrec_any_uninline;
    (rule2)->func_bonus_dat = (void*)tmp;
    int k = 0;
    while ((k) < (((rule1)->pattern).len())) {
      ((rule2)->pattern).append(((rule1)->pattern).ith(k));
      k = (k) + (1);
    }
  }
  static
  void remove_all_left_recursion(gram_rules* rules, string_list* nonterm_symbs){
    bool has_changed = true;
    while (has_changed) {
      has_changed = false;
      int i = 0;
      while ((i) < ((rules)->len())) {
        gram_rule_t* rule = (rules)->ith(i);
        if (((rule)->pattern).len()) {
          gram_symbol_t first_sym = ((rule)->pattern).ith((((rule)->pattern).len()) - (1));
          if ((((int)(first_sym).kind) == (2)) && (((((first_sym).dat).NonTerm_dat).symb) < ((rule)->result))) {
            int j = 0;
            while ((j) < ((rules)->len())) {
              gram_rule_t rule2 = *((rules)->ith(j));
              if (((rule2).result) == ((((first_sym).dat).NonTerm_dat).symb)) {
                gram_rule_t* newrule = (gram_rule_t*)malloc(sizeof(gram_rule_t));
                *(newrule) = *(rule);
                (newrule)->pattern = ((rule)->pattern).deepcopy();
                inline_rule(&(rule2), newrule);
                (rules)->append(newrule);
              }
              j = (j) + (1);
            }
            (rule)->del();
            free(rule);
            (rules)->remove(i);
            has_changed = true;
            i = (i) - (1);
          }
        }
        remove_direct_left_recursion(rules, nonterm_symbs);
        i = (i) + (1);
      }
    }
  }
  static
  void remove_useless_rules(gram_rules* rules, string_list nonterm_symbs){
    int i = 0;
    while ((i) < ((rules)->len())) {
      gram_rule_t* rule1 = (rules)->ith(i);
      int j = (i) + (1);
      while ((j) < ((rules)->len())) {
        gram_rule_t* rule2 = (rules)->ith(j);
        if ((rule1) == (rule2)) {
          printf("WARNING: found shadow copy of following rule:");
          (rule2)->print(nonterm_symbs);
          exit(-(1));
          (rules)->remove(j);
          j = (j) - (1);
        }
        j = (j) + (1);
      }
      i = (i) + (1);
    }
    i = 0;
    while ((i) < ((rules)->len())) {
      gram_rule_t* rule1 = (rules)->ith(i);
      int j = (i) + (1);
      while ((j) < ((rules)->len())) {
        gram_rule_t* rule2 = (rules)->ith(j);
        if ((rule1)->eq(*(rule2))) {
          (rules)->remove(j);
          (rule2)->del();
          free(rule2);
          j = (j) - (1);
        }
        j = (j) + (1);
      }
      i = (i) + (1);
    }
    i = 0;
    while ((i) < ((rules)->len())) {
      gram_rule_t* rule1 = (rules)->ith(i);
      symlist sl = (rule1)->pattern;
      if (((((sl).len()) == (1)) && (((int)((sl).ith(0)).kind) == (2))) && ((((((sl).ith(0)).dat).NonTerm_dat).symb) == ((rule1)->result))) {
        (rules)->remove(i);
        (rule1)->del();
        free(rule1);
        i = (i) - (1);
      }
      i = (i) + (1);
    }
  }
  static
  bool _nonterm_inclusion(gram_rules* rules, int nt1, int nt2){
    bool ret = true;
    int i = 0;
    while ((i) < ((rules)->len())) {
      gram_rule_t rule1 = *((rules)->ith(i));
      if (((rule1).result) == (nt1)) {
        bool found_match = false;
        int j = (i) + (1);
        while ((j) < ((rules)->len())) {
          gram_rule_t rule2 = *((rules)->ith(j));
          if (((rule2).result) == (nt2)) {
            (rule2).pattern = ((rule2).pattern).deepcopy();
            int k = 0;
            while ((k) < (((rule2).pattern).len())) {
              gram_symbol_t* s = ((rule2).pattern).ith_ref(k);
              if ((((int)(s)->kind) == (2)) && (((((s)->dat).NonTerm_dat).symb) == (nt2))) {
                (((s)->dat).NonTerm_dat).symb = nt1;
              }
              k = (k) + (1);
            }
            (rule2).result = nt1;
            found_match = (found_match) || ((rule1).eq(rule2));
            ((rule2).pattern).del();
          }
          j = (j) + (1);
        }
        ret = (ret) && (found_match);
      }
      i = (i) + (1);
    }
    return ret;
  }
  static
  void fuse_identical_nonterms(gram_rules* rules, string_list* nonterm_symbs){
    int n1 = 0;
    while ((n1) < ((nonterm_symbs)->len())) {
      int n2 = (n1) + (1);
      while ((n2) < ((nonterm_symbs)->len())) {
        if ((_nonterm_inclusion(rules, n1, n2)) && (_nonterm_inclusion(rules, n2, n1))) {
          if (((n2) + (1)) == ((nonterm_symbs)->len())) {
            (nonterm_symbs)->remove(n2);
          }
          int i = 0;
          while ((i) < ((rules)->len())) {
            gram_rule_t* rule = (rules)->ith(i);
            if (((rule)->result) == (n2)) {
              (rules)->remove(i);
              (rule)->del();
              free(rule);
              i = (i) - (1);
            } else {
              int k = 0;
              while ((k) < (((rule)->pattern).len())) {
                gram_symbol_t* s = ((rule)->pattern).ith_ref(k);
                if ((((int)(s)->kind) == (2)) && (((((s)->dat).NonTerm_dat).symb) == (n2))) {
                  (((s)->dat).NonTerm_dat).symb = n1;
                }
                k = (k) + (1);
              }
            }
            i = (i) + (1);
          }
        }
        n2 = (n2) + (1);
      }
      n1 = (n1) + (1);
    }
  }
  static
  void order_rules_by_nonterm(gram_rules* rules, string_list nonterm_symbs){
    int i = 0;
    gram_rules new_rules;
    (new_rules).init();
    while ((i) < ((nonterm_symbs).len())) {
      int j = 0;
      while ((j) < ((rules)->len())) {
        gram_rule_t* rule = (rules)->ith(j);
        if (((rule)->result) == (i)) {
          (new_rules).append(rule);
        }
        j = (j) + (1);
      }
      i = (i) + (1);
    }
    (rules)->del();
    *(rules) = new_rules;
  }
  static
  bool apply_direct_left_factoring(gram_rules* rules, string_list* nonterm_symbs, int max_iter = INT_MAX){
    bool changed = false;
    int nt = 0;
    int rules_len = (rules)->len();
    int i = 0;
    while ((i) < (rules_len)) {
      gram_rule_t* rule1 = (rules)->ith(i);
      int r1_pt_len = ((rule1)->pattern).len();
      int nt = (rule1)->result;
      if (((rule1)->pattern).len()) {
        bool do_factorize = false;
        int j = (i) + (1);
        while (((j) < (rules_len)) && ((((rules)->ith(j))->result) == (nt))) {
          gram_rule_t* rule2 = (rules)->ith(j);
          int r2_pt_len = ((rule2)->pattern).len();
          if (((rule2)->pattern).len()) {
            if ((((rule1)->pattern).ith((r1_pt_len) - (1))).eq(((rule2)->pattern).ith((r2_pt_len) - (1)))) {
              do_factorize = true;
              j = (INT_MAX) - (1);
            }
          }
          j = (j) + (1);
        }
        if (do_factorize) {
          changed = true;
          char* new_nonterm_str = (char*)malloc(((strlen((nonterm_symbs)->ith(nt))) + (1)) + (10));
          sprintf(new_nonterm_str, "lf%x_%s", (nonterm_symbs)->len(), (nonterm_symbs)->ith(nt));
          int new_nonterm = string_list_thingy(nonterm_symbs, new_nonterm_str);
          if (((new_nonterm) + (1)) != ((nonterm_symbs)->len())) {
            printf("name conflict!\n");
            exit(EXIT_FAILURE);
          }
          gram_rule_t* newrule = (gram_rule_t*)malloc(sizeof(gram_rule_t));
          (newrule)->init_bonus_func_data(nt, _gram_rule_ret_factor_join, nullptr);
          ((newrule)->pattern).push(((rule1)->pattern).ith((r1_pt_len) - (1)));
          (newrule)->add_nonterm(new_nonterm);
          int j = i;
          while (((j) < (rules_len)) && ((((rules)->ith(j))->result) == (nt))) {
            gram_rule_t* rule2 = (rules)->ith(j);
            int r2_pt_len = ((rule2)->pattern).len();
            if (((rule2)->pattern).len()) {
              if ((((newrule)->pattern).ith(1)).eq(((rule2)->pattern).ith((r2_pt_len) - (1)))) {
                void** tmp = (void**)malloc((sizeof(*(tmp))) * (2));
                tmp[0] = (void*)(rule2)->result_function;
                tmp[1] = (rule2)->func_bonus_dat;
                (rule2)->result = new_nonterm;
                (rule2)->result_function = _gram_rule_ret_factor_accu;
                (rule2)->func_bonus_dat = (void*)tmp;
                ((rule2)->pattern).remove((r2_pt_len) - (1));
              }
            }
            j = (j) + (1);
          }
          (rules)->append(newrule);
          i = (j) - (1);
        }
      }
      i = (i) + (1);
    }
    order_rules_by_nonterm(rules, *(nonterm_symbs));
    if ((!(changed)) || ((max_iter) <= (1))) {
      return changed;
    } else {
      apply_direct_left_factoring(rules, nonterm_symbs, (max_iter) - (1));
      return true;
    }
  }
  static
  void fix_factoring_conflicts(gram_rules* rules, string_list* nonterm_symbs, int max_iter = 50){
    max_iter = (max_iter) - (1);
    order_rules_by_nonterm(rules, *(nonterm_symbs));
    bool has_changed = apply_direct_left_factoring(rules, nonterm_symbs, INT_MAX);
    term_set* Fi = compute_first_sets(*(rules), *(nonterm_symbs));
    term_set* Fi_rules = (Fi) + ((nonterm_symbs)->len());
    term_set* Fi_direct = compute_first_sets(*(rules), *(nonterm_symbs), true);
    term_ptr epsilon;
    (epsilon).init_null();
    term_set indirect_first;
    (indirect_first).init();
    int last_nonterm = -(1);
    int i = 0;
    int rules_len = (rules)->len();
    int start_of_nonterm;
    while ((i) < (rules_len)) {
      gram_rule_t* rule = (rules)->ith(i);
      if (((rule)->result) != (last_nonterm)) {
        last_nonterm = (rule)->result;
        start_of_nonterm = i;
        (indirect_first).del();
        (indirect_first).init();
      }
      if ((((rule)->pattern).len()) >= (1)) {
        gram_symbol_t first_sym;
        first_sym = ((rule)->pattern).ith((((rule)->pattern).len()) - (1));
        if (((int)(first_sym).kind) == (2)) {
          if (((Fi_rules[i]).test_intersect(Fi_direct[(rule)->result])) || ((Fi_rules[i]).test_intersect(indirect_first))) {
            printf("inlining on ");
            (rule)->print(*(nonterm_symbs));
            has_changed = true;
            (rules)->remove(i);
            int j = 0;
            while ((j) < (rules_len)) {
              gram_rule_t* rule2 = (rules)->ith(j);
              if (((rule2)->result) == ((((first_sym).dat).NonTerm_dat).symb)) {
                gram_rule_t* newrule = (gram_rule_t*)malloc(sizeof(gram_rule_t));
                *(newrule) = *(rule);
                (newrule)->pattern = ((rule)->pattern).deepcopy();
                inline_rule(rule2, newrule);
                (rules)->append(newrule);
              }
              j = (j) + (1);
            }
            i = (INT_MAX) - (1);
          } else {
            (indirect_first).union_with(Fi_rules[i]);
            (indirect_first).remove(epsilon);
          }
        }
      }
      i = (i) + (1);
    }
    free(Fi);
    free(Fi_direct);
    (indirect_first).del();
    if ((max_iter) <= (0)) {
      has_changed = false;
      printf("fix_factoring_conflicts reached max iteration count\n");
    }
    if (has_changed) {
      fix_factoring_conflicts(rules, nonterm_symbs, max_iter);
    }
  }
};
gram_rule_t* make_rule(const char* str, void* (*rule_result_function)(clist_voidptr), string_list* nonterm_symbs){
  char* tmp;
  if (((str[0]) != (36)) || ((str[1]) == (36))) {
    printf("rule initial symbol must be a nonterminal\n");
    exit(EXIT_FAILURE);
  }
  str = (str) + (1);
  gram_rule_t ret;
  (ret).init(string_list_thingy(nonterm_symbs, copy_string_until_char(&(str), 32)), rule_result_function);
  while ((*(str)) && ((*(str)) == (32))) {
    str = (str) + (1);
  }
  if (((str[0]) != (45)) || ((str[1]) != (62))) {
    printf("expected \"->\" after initial symbol of rule\n");
    exit(EXIT_FAILURE);
  }
  str = (str) + (2);
  while (*(str)) {
    while ((*(str)) && ((*(str)) == (32))) {
      str = (str) + (1);
    }
    if (((str[0]) == (36)) && ((str[1]) == (123))) {
      str = (str) + (2);
      tmp = copy_string_until_char(&(str), 125);
      (ret).add_exact(tmp);
      free(tmp);
      tmp = nullptr;
    } else
    if (((str[0]) == (36)) && ((str[1]) == (91))) {
      str = (str) + (2);
      tmp = copy_string_until_char(&(str), 93);
      (ret).add_term(tmp);
      free(tmp);
      tmp = nullptr;
    } else
    if ((str[0]) == (36)) {
      str = (str) + (1);
      (ret).add_nonterm(string_list_thingy(nonterm_symbs, copy_string_until_char(&(str), 32)));
    } else
    if ((str[0]) == (64)) {
      str = (str) + (1);
      tmp = copy_string_until_char(&(str), 32);
      (ret).add_term(tmp);
      free(tmp);
      tmp = nullptr;
    } else {
      tmp = copy_string_until_char(&(str), 32);
      (ret).add_exact(tmp);
      free(tmp);
      tmp = nullptr;
    }
  }
  gram_rule_t* ptrret = (gram_rule_t*)malloc(sizeof(gram_rule_t));
  *(ptrret) = ret;
  return ptrret;
}
