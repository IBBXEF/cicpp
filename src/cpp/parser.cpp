
#pragma once

#include "utils.cpp"
// #include "ast.cpp"
#include "parser.c"

parsing_ast parse_file(const char* path);
string_list included_files;

void* gram_rule_elt_n0(clist_voidptr l) {
    if (l.len() > 0) {
        return l.ith(0);
    }
    return nullptr;
}
void* gram_rule_elt_n1(clist_voidptr l) {
    if (l.len() > 1) {
        return l.ith(1);
    }
    return nullptr;
}
void* gram_rule_elt_n2(clist_voidptr l) {
    if (l.len() > 2) {
        return l.ith(2);
    }
    return nullptr;
}
void* gram_rule_binop(clist_voidptr l) {
    parsing_expr* ret = (parsing_expr*)malloc(sizeof(parsing_expr));
    ret->kind = parsing_expr::Binop;
    ret->dat.Binop_dat.op = ((token*)l.ith(1))->dat.Binop_dat.op;
    ret->dat.Binop_dat.e1 = (parsing_expr*)l.ith(0);
    ret->dat.Binop_dat.e2 = (parsing_expr*)l.ith(2);
    return ret;
}
void* gram_rule_unop(clist_voidptr l) {
    parsing_expr* ret = (parsing_expr*)malloc(sizeof(parsing_expr));
    ret->kind = parsing_expr::Unop;
    ret->dat.Unop_dat.op = ((token*)l.ith(0))->dat.Unop_dat.op;
    ret->dat.Unop_dat.e = (parsing_expr*)l.ith(1);
    return ret;
}
void* gram_rule_neg(clist_voidptr l) {
    parsing_expr* ret = (parsing_expr*)malloc(sizeof(parsing_expr));
    ret->kind = parsing_expr::Unop;
    ret->dat.Unop_dat.op.kind = unop::Neg;
    ret->dat.Unop_dat.e = (parsing_expr*)l.ith(1);
    return ret;
}
void* gram_rule_dot(clist_voidptr l) {
    parsing_expr* ret = (parsing_expr*)malloc(sizeof(parsing_expr));
    ret->kind = parsing_expr::Field;
    ret->dat.Field_dat.e = (parsing_expr*)l.ith(0);
    ret->dat.Field_dat.field = ((token*)l.ith(2))->dat.Ident_dat.str;
    return ret;
}
void* gram_rule_arrow(clist_voidptr l) {
    parsing_expr* ret = (parsing_expr*)malloc(sizeof(parsing_expr));
    ret->kind = parsing_expr::Arrow;
    ret->dat.Arrow_dat.e = (parsing_expr*)l.ith(0);
    ret->dat.Arrow_dat.field = ((token*)l.ith(2))->dat.Ident_dat.str;
    return ret;
}
void* gram_rule_deref(clist_voidptr l) {
    parsing_expr* ret = (parsing_expr*)malloc(sizeof(parsing_expr));
    ret->kind = parsing_expr::Unop;
    ret->dat.Unop_dat.op.kind = unop::Deref;
    ret->dat.Unop_dat.e = (parsing_expr*)l.ith(1);
    return ret;
}
void* gram_rule_addr(clist_voidptr l) {
    parsing_expr* ret = (parsing_expr*)malloc(sizeof(parsing_expr));
    ret->kind = parsing_expr::Unop;
    ret->dat.Unop_dat.op.kind = unop::Addr;
    ret->dat.Unop_dat.e = (parsing_expr*)l.ith(1);
    return ret;
}
void* gram_rule_int(clist_voidptr l) {
    parsing_expr* ret = (parsing_expr*)malloc(sizeof(parsing_expr));
    ret->kind = parsing_expr::Vint;
    ret->dat.Vint_dat.i = ((token*)l.ith(0))->dat.VInt_dat.i;
    return ret;
}
void* gram_rule_string(clist_voidptr l) {
    parsing_expr* ret = (parsing_expr*)malloc(sizeof(parsing_expr));
    ret->kind = parsing_expr::Vstr;
    ret->dat.Vstr_dat.str = ((token*)l.ith(0))->dat.VString_dat.str;
    return ret;
}
void* gram_rule_var(clist_voidptr l) {
    parsing_expr* ret = (parsing_expr*)malloc(sizeof(parsing_expr));
    ret->kind = parsing_expr::Ident;
    ret->dat.Ident_dat.str = ((token*)l.ith(0))->dat.Ident_dat.str;
    return ret;
}
void* gram_rule_array(clist_voidptr l) {
    parsing_expr* ret = (parsing_expr*)malloc(sizeof(parsing_expr));
    ret->kind = parsing_expr::Array;
    ret->dat.Array_dat.arr = (parsing_expr*)l.ith(0);
    ret->dat.Array_dat.ind = (parsing_expr*)l.ith(2);
    return ret;
}
void* gram_rule_func(clist_voidptr l) {
    parsing_expr* ret = (parsing_expr*)malloc(sizeof(parsing_expr));
    ret->kind = parsing_expr::Fcall;
    ret->dat.Fcall_dat.func = (parsing_expr*)l.ith(0);
    ret->dat.Fcall_dat.args = *(parsing_exprlist*)l.ith(2);
    free(l.ith(2));

    return ret;
}
void* gram_rule_list_push_2nd(clist_voidptr l) {
    clist_voidptr* ret = (clist_voidptr*)l.ith(2);
    ret->push(l.ith(0));
    return l.ith(2);
}
void* gram_rule_strlist_push(clist_voidptr l) {
    string_list* ret = (string_list*)l.ith(2);
    ret->push(((token*)l.ith(0))->dat.VString_dat.str);
    return ret;
}
void* gram_rule_strlist_base(clist_voidptr l) {
    string_list* ret = (string_list*)malloc(sizeof(string_list));
    ret->init();
    ret->push(((token*)l.ith(0))->dat.VString_dat.str);
    return ret;
}
void* gram_rule_list_push_1st(clist_voidptr l) {
    clist_voidptr* ret = (clist_voidptr*)l.ith(1);
    ret->push(l.ith(0));
    return l.ith(1);
}
void* gram_rule_list_base(clist_voidptr l) {
    clist_voidptr* ret = (clist_voidptr*)malloc(sizeof(clist_voidptr));
    ret->init();
    ret->append(l.ith(0));
    return ret;
}
void* gram_rule_list_empty(clist_voidptr l) {
    clist_voidptr* ret = (clist_voidptr*)malloc(sizeof(clist_voidptr));
    ret->init();
    return ret;
}
void* gram_rule_typecast(clist_voidptr l) {
    parsing_expr* ret = (parsing_expr*)malloc(sizeof(parsing_expr));
    ret->kind = parsing_expr::Typecast;
    ret->dat.Typecast_dat.e = (parsing_expr*)l.ith(0);
    ret->dat.Typecast_dat.t = *(parsing_typ*)l.ith(2);
    free(l.ith(2));
    return ret;
}
void* gram_rule_lambda(clist_voidptr l) {
    // parsing_expr* ret = (parsing_expr*)malloc(sizeof(parsing_expr));
    // ret->kind = parsing_expr::Typecast;
    // ret->dat.typecast_dat.v = (parsing_expr*)l.ith(0);
    // ret->dat.typecast_dat.t = (parsing_typ*)l.ith(2);
    return nullptr;
}
void* gram_rule_constr0(clist_voidptr l) {
    parsing_expr* ret = (parsing_expr*)malloc(sizeof(parsing_expr));
    ret->kind = parsing_expr::IndConstr;
    ret->dat.IndConstr_dat.t = *(parsing_typ*)l.ith(1);
    free(l.ith(1));
    ret->dat.IndConstr_dat.constr = ((token*)l.ith(2))->dat.Ident_dat.str;
    ret->dat.IndConstr_dat.args.init();
    return ret;
}
void* gram_rule_constr(clist_voidptr l) {
    parsing_expr* ret = (parsing_expr*)malloc(sizeof(parsing_expr));
    ret->kind = parsing_expr::IndConstr;
    ret->dat.IndConstr_dat.t = *(parsing_typ*)l.ith(1);
    free(l.ith(1));
    ret->dat.IndConstr_dat.constr = ((token*)l.ith(2))->dat.Ident_dat.str;
    ret->dat.IndConstr_dat.args = *(string_list*)l.ith(4);
    free(l.ith(4));
    return ret;
}
void* gram_rule_typ_base(clist_voidptr l) {
    parsing_typ* ret = (parsing_typ*)malloc(sizeof(parsing_typ));
    token n = *(token*)l.ith(0);
    if (n.kind == token::TVoid) {
        ret->kind = parsing_typ::Tvoid;
    } else if (n.kind == token::TInt) {
        ret->kind = parsing_typ::Tint;
    } else if (n.kind == token::TChar) {
        ret->kind = parsing_typ::Tchar;
    } else if (n.kind == token::TBool) {
        ret->kind = parsing_typ::Tbool;
    } else if (n.kind == token::Ident) {
        ret->kind = parsing_typ::Tident;
        ret->dat.Tident_dat.name = n.dat.Ident_dat.str;
    } else {
        printf("impossible token kind\n");
        exit(-1);
    }
    return ret;
}
void* gram_rule_typ_ptr(clist_voidptr l) {
    parsing_typ* ret = (parsing_typ*)malloc(sizeof(parsing_typ));
    ret->kind = parsing_typ::Tptr;
    ret->dat.Tptr_dat.t = (parsing_typ*)l.ith(0);
    return ret;
}
void* gram_rule_typ_fptr(clist_voidptr l) {
    parsing_typ* ret = (parsing_typ*)malloc(sizeof(parsing_typ));
    ret->kind = parsing_typ::Tfunptr;
    ret->dat.Tfunptr_dat.ret_t = (parsing_typ*)l.ith(2);
    ret->dat.Tfunptr_dat.args_t.init();
    ret->dat.Tfunptr_dat.args_t.push((parsing_typ*)l.ith(0));
    return ret;
}
void* gram_rule_typ_cst(clist_voidptr l) {
    parsing_typ* ret = (parsing_typ*)malloc(sizeof(parsing_typ));
    ret->kind = parsing_typ::Tconst;
    ret->dat.Tconst_dat.t = (parsing_typ*)l.ith(1);
    return ret;
}
void* gram_rule_typ_cstpar(clist_voidptr l) {
    parsing_typ* ret = (parsing_typ*)malloc(sizeof(parsing_typ));
    ret->kind = parsing_typ::Tconst;
    ret->dat.Tconst_dat.t = (parsing_typ*)l.ith(2);
    return ret;
}
void* gram_rule_typeof(clist_voidptr l) {
    parsing_typ* ret = (parsing_typ*)malloc(sizeof(parsing_typ));
    ret->kind = parsing_typ::Typeof;
    ret->dat.Typeof_dat.e = (parsing_expr*)l.ith(2);
    return ret;
}
void* gram_rule_instr_decl(clist_voidptr l) {
    parsing_instr* ret = (parsing_instr*)malloc(sizeof(parsing_instr));
    ret->kind = parsing_instr::Decl;
    ret->dat.Decl_dat.d = *(parsing_decl*)l.ith(0);
    free(l.ith(0));
    return ret;
}
void* gram_rule_instr_assign(clist_voidptr l) {
    parsing_instr* ret = (parsing_instr*)malloc(sizeof(parsing_instr));
    ret->kind = parsing_instr::Set;
    ret->dat.Set_dat.l = *(parsing_expr*)l.ith(0);
    ret->dat.Set_dat.r = *(parsing_expr*)l.ith(2);
    free(l.ith(0));
    free(l.ith(2));
    return ret;
}
void* gram_rule_instr_ret_smth(clist_voidptr l) {
    parsing_instr* ret = (parsing_instr*)malloc(sizeof(parsing_instr));
    ret->kind = parsing_instr::Return;
    ret->dat.Return_dat.e = (parsing_expr*)l.ith(1);
    return ret;
}
void* gram_rule_instr_ret_no(clist_voidptr l) {
    parsing_instr* ret = (parsing_instr*)malloc(sizeof(parsing_instr));
    ret->kind = parsing_instr::Return;
    ret->dat.Return_dat.e = nullptr;
    return ret;
}
void* gram_rule_instr_fcall(clist_voidptr l) {
    parsing_instr* ret = (parsing_instr*)malloc(sizeof(parsing_instr));
    ret->kind = parsing_instr::Fcall;
    ret->dat.Fcall_dat.call = *(parsing_expr*)l.ith(0);
    free(l.ith(0));
    return ret;
}
void* gram_rule_instr_while(clist_voidptr l) {
    parsing_instr* ret = (parsing_instr*)malloc(sizeof(parsing_instr));
    ret->kind = parsing_instr::While;
    ret->dat.While_dat.b = *(parsing_expr*)l.ith(1);
    ret->dat.While_dat.loop = *(parsing_instrlist*)l.ith(3);
    free(l.ith(1));
    free(l.ith(3));
    return ret;
}
void* gram_rule_instr_if(clist_voidptr l) {
    parsing_instr* ret = (parsing_instr*)malloc(sizeof(parsing_instr));
    ret->kind = parsing_instr::If;
    ret->dat.If_dat.b = *(parsing_expr*)l.ith(1);
    ret->dat.If_dat.truebrc = *(parsing_instrlist*)l.ith(3);
    ret->dat.If_dat.falsebrc = *(parsing_instrlist*)l.ith(5);
    free(l.ith(1));
    free(l.ith(3));
    free(l.ith(5));
    return ret;
}
void* gram_rule_instr_elif(clist_voidptr l) {
    parsing_instr* instr_ret = (parsing_instr*)malloc(sizeof(parsing_instr));
    instr_ret->kind = parsing_instr::If;
    instr_ret->dat.If_dat.b = *(parsing_expr*)l.ith(1);
    instr_ret->dat.If_dat.truebrc = *(parsing_instrlist*)l.ith(3);
    instr_ret->dat.If_dat.falsebrc = *(parsing_instrlist*)l.ith(5);
    free(l.ith(1));
    free(l.ith(3));
    free(l.ith(5));

    clist_voidptr* ret = (clist_voidptr*)malloc(sizeof(clist_voidptr));
    ret->init();
    ret->push(instr_ret);
    return ret;
}
void* gram_rule_instr_match(clist_voidptr l) {
    parsing_instr* ret = (parsing_instr*)malloc(sizeof(parsing_instr));
    ret->kind = parsing_instr::Match;
    ret->dat.Match_dat.e = *(parsing_expr*)l.ith(1);
    ret->dat.Match_dat.t = *(parsing_typ*)l.ith(3);
    ret->dat.Match_dat.branches = *(match_branches_list*)l.ith(5);
    free(l.ith(1));
    free(l.ith(3));
    free(l.ith(5));
    return ret;
}
void* gram_rule_instr_match_tl(clist_voidptr l) {
    match_branch* brch = (match_branch*)malloc(sizeof(match_branch));
    brch->fields.init();
    brch->matched_symb = ((token*)l.ith(1))->dat.Ident_dat.str;
    brch->instrs = *(parsing_instrlist*)l.ith(4);
    free(l.ith(4));

    ((clist_voidptr*)l.ith(6))->push(brch);
    return l.ith(6);
}
void* gram_rule_instr_match_tl2(clist_voidptr l) {
    match_branch* brch = (match_branch*)malloc(sizeof(match_branch));
    brch->matched_symb = ((token*)l.ith(1))->dat.Ident_dat.str;
    brch->fields = *(string_list*)l.ith(3);
    free(l.ith(3));
    brch->instrs = *(parsing_instrlist*)l.ith(7);
    free(l.ith(7));

    ((clist_voidptr*)l.ith(9))->push(brch);
    return l.ith(9);
}
void* gram_rule_vardecl(clist_voidptr l) {
    parsing_decl* ret = (parsing_decl*)malloc(sizeof(parsing_decl));
    ret->kind = parsing_decl::Var;
    ret->dat.Var_dat.name = ((token*)l.ith(1))->dat.Ident_dat.str;
    ret->dat.Var_dat.t = *(parsing_typ*)l.ith(0);
    ret->dat.Var_dat.vlue = nullptr;
    free(l.ith(0));
    return ret;
}
void* gram_rule_vardecl_vlue(clist_voidptr l) {
    parsing_decl* ret = (parsing_decl*)malloc(sizeof(parsing_decl));
    ret->kind = parsing_decl::Var;
    ret->dat.Var_dat.name = ((token*)l.ith(1))->dat.Ident_dat.str;
    ret->dat.Var_dat.t = *(parsing_typ*)l.ith(0);
    ret->dat.Var_dat.vlue = (parsing_expr*)l.ith(3);
    free(l.ith(0));
    return ret;
}
void* gram_rule_funcdecl(clist_voidptr l) {
    parsing_decl* ret = (parsing_decl*)malloc(sizeof(parsing_decl));
    ret->kind = parsing_decl::Func;
    ret->dat.Func_dat.name = ((token*)l.ith(2))->dat.Ident_dat.str;
    ret->dat.Func_dat.ret_t = *(parsing_typ*)l.ith(1);
    ret->dat.Func_dat.args_decls = *(parsing_decllist*)l.ith(4);
    ret->dat.Func_dat.instrs = *(parsing_instrlist*)l.ith(7);
    free(l.ith(1));
    free(l.ith(4));
    free(l.ith(7));
    return ret;
}
void* gram_rule_funcprot(clist_voidptr l) { // TODO: remove function prototyping
    parsing_decl* ret = (parsing_decl*)malloc(sizeof(parsing_decl));
    ret->kind = parsing_decl::Func;
    ret->dat.Func_dat.name = ((token*)l.ith(2))->dat.Ident_dat.str;
    ret->dat.Func_dat.ret_t = *(parsing_typ*)l.ith(1);
    ret->dat.Func_dat.args_decls = *(parsing_decllist*)l.ith(4);
    ret->dat.Func_dat.instrs.init();
    free(l.ith(1));
    free(l.ith(4));
    return ret;
}
void* gram_rule_type(clist_voidptr l) {
    parsing_decl* ret = (parsing_decl*)malloc(sizeof(parsing_decl));
    ret->kind = parsing_decl::Type;
    ret->dat.Type_dat.name = ((token*)l.ith(1))->dat.Ident_dat.str;
    type_constr_list* tmp = (type_constr_list*)l.ith(3);
    ret->dat.Type_dat.constrs = *tmp;
    ret->dat.Type_dat.other_decls = *(parsing_decllist*)(tmp+1);
    free(tmp);
    if (!ret->dat.Type_dat.constrs.len()) {
        type_constr* unit = (type_constr*)malloc(sizeof(type_constr));
        unit->fields.init();
        unit->name = "_";
        ret->dat.Type_dat.constrs.push(unit);
    }
    return ret;
}
void* gram_rule_type_templ(clist_voidptr l) {
    parsing_decl* tdecl = (parsing_decl*)malloc(sizeof(parsing_decl));
    tdecl->kind = parsing_decl::Type;
    tdecl->dat.Type_dat.name = ((token*)l.ith(4))->dat.Ident_dat.str;
    type_constr_list* tmp = (type_constr_list*)l.ith(6);
    tdecl->dat.Type_dat.constrs = *tmp;
    tdecl->dat.Type_dat.other_decls = *(parsing_decllist*)(tmp+1);
    if (!tdecl->dat.Type_dat.constrs.len()) {
        type_constr* unit = (type_constr*)malloc(sizeof(type_constr));
        unit->fields.init();
        unit->name = "_";
        tdecl->dat.Type_dat.constrs.push(unit);
    }
    parsing_decl* ret = (parsing_decl*)malloc(sizeof(parsing_decl));
    ret->kind = parsing_decl::Templated;
    ret->dat.Templated_dat.d = tdecl;
    ret->dat.Templated_dat.name = tdecl->dat.Type_dat.name;
    ret->dat.Templated_dat.param_names = *(string_list*)l.ith(2);
    free(l.ith(2));
    free(tmp);
    return ret;
}
void* gram_rule_specialize(clist_voidptr l) {
    parsing_decl* ret = (parsing_decl*)malloc(sizeof(parsing_decl));
    ret->kind = parsing_decl::Specialize;
    ret->dat.Specialize_dat.params = *(parsing_typlist*)l.ith(3);
    ret->dat.Specialize_dat.templated_t = ((token*)l.ith(1))->dat.VString_dat.str;
    ret->dat.Specialize_dat.newname = ((token*)l.ith(6))->dat.VString_dat.str;
    free((clist_voidptr*)l.ith(3));
    return ret;
}
void* gram_rule_locdecl_empty(clist_voidptr l) {
    clist_voidptr* ret = (clist_voidptr*)malloc(sizeof(type_constr_list) + sizeof(parsing_decllist));
    ret[0].init();
    ret[1].init();
    return ret;
}
void* gram_rule_locdecl_decl(clist_voidptr l) {
    clist_voidptr* tmp = (clist_voidptr*)l.ith(1);
    tmp[1].push((parsing_decl*)l.ith(0));
    return l.ith(1);
}
void* gram_rule_decl_static(clist_voidptr l) {
    parsing_decl* d = (parsing_decl*)malloc(sizeof(parsing_decl));
    d->kind = parsing_decl::Static;
    d->dat.Static_dat.d = (parsing_decl*)l.ith(1);
    clist_voidptr* tmp = (clist_voidptr*)l.ith(2);
    tmp[1].push(d);
    return l.ith(2);
}
void* gram_rule_locdecl_enum(clist_voidptr l) {
    type_constr* cstr = (type_constr*)malloc(sizeof(type_constr));
    cstr->fields.init();
    cstr->name = ((token*)l.ith(0))->dat.Ident_dat.str;
    clist_voidptr* tmp = (clist_voidptr*)l.ith(2);
    tmp[0].push(cstr);
    return l.ith(2);
}
void* gram_rule_locdecl_cstr(clist_voidptr l) {
    type_constr* cstr = (type_constr*)malloc(sizeof(type_constr));
    cstr->fields = *(parsing_decllist*)l.ith(2);
    free(l.ith(2));
    cstr->name = ((token*)l.ith(0))->dat.Ident_dat.str;
    clist_voidptr* tmp = (clist_voidptr*)l.ith(5);
    tmp[0].push(cstr);
    return l.ith(5);
}
void* gram_rule_include_c(clist_voidptr l) {
    parsing_decl* ret = (parsing_decl*)malloc(sizeof(parsing_decl));
    ret->kind = parsing_decl::Include_C;
    ret->dat.Include_C_dat.file = ((token*)l.ith(2))->dat.VString_dat.str;
    return ret;
}
void* gram_rule_include(clist_voidptr l) {
    parsing_decllist* prog = (parsing_decllist*)l.ith(3);
    const char* path = ((token*)l.ith(2))->dat.VString_dat.str;
    if (string_list_find(included_files, path) < 0) {
        included_files.push(path);
        parsing_ast included_ast = parse_file(path);
        included_ast.decls.fuse(*prog);
        *prog = included_ast.decls;
    }
    return l.ith(3);
}


string_list nonterm_symbs;
gram_rule_t::parsing_table prog_table;

gram_rule_t::gram_rules make_rules() {
    nonterm_symbs.init();
    gram_rule_t::gram_rules ret;
    ret.init();

    ret.append( make_rule("$ExprAtom   -> @ident"                , gram_rule_var           , &nonterm_symbs) );
    ret.append( make_rule("$ExprAtom   -> ( $Expr )"             , gram_rule_elt_n1        , &nonterm_symbs) );
    ret.append( make_rule("$ExprAtom   -> @0"                    , gram_rule_int           , &nonterm_symbs) );
    ret.append( make_rule("$ExprAtom   -> @\"string\""           , gram_rule_string        , &nonterm_symbs) );

    ret.append( make_rule("$ExprStru   -> $ExprAtom"             , gram_rule_elt_n0        , &nonterm_symbs) );
    ret.append( make_rule("$ExprStru   -> $ExprStru . @ident"    , gram_rule_dot           , &nonterm_symbs) );
    ret.append( make_rule("$ExprStru   -> $ExprStru -> @ident"   , gram_rule_arrow         , &nonterm_symbs) );
    ret.append( make_rule("$ExprStru   -> $ExprStru [ $Expr ]"   , gram_rule_array         , &nonterm_symbs) );
    ret.append( make_rule("$ExprStru   -> $ExprStru ( $Arglist )", gram_rule_func          , &nonterm_symbs) );

    ret.append( make_rule("$ExprUnary  -> $ExprStru"             , gram_rule_elt_n0        , &nonterm_symbs) );
    ret.append( make_rule("$ExprUnary  -> @! $ExprUnary"         , gram_rule_unop          , &nonterm_symbs) );
    ret.append( make_rule("$ExprUnary  -> -  $ExprUnary"         , gram_rule_neg           , &nonterm_symbs) );
    ret.append( make_rule("$ExprUnary  -> & $ExprUnary"          , gram_rule_addr          , &nonterm_symbs) );
    ret.append( make_rule("$ExprUnary  -> * $ExprUnary"          , gram_rule_deref         , &nonterm_symbs) );

    ret.append( make_rule("$ExprMul    -> $ExprUnary"            , gram_rule_elt_n0        , &nonterm_symbs) );
    ret.append( make_rule("$ExprMul    -> $ExprMul * $ExprUnary" , gram_rule_binop         , &nonterm_symbs) );
    ret.append( make_rule("$ExprMul    -> $ExprMul / $ExprUnary" , gram_rule_binop         , &nonterm_symbs) );

    ret.append( make_rule("$ExprAdd    -> $ExprMul"              , gram_rule_elt_n0        , &nonterm_symbs) );
    ret.append( make_rule("$ExprAdd    -> $ExprAdd + $ExprMul"   , gram_rule_binop         , &nonterm_symbs) );
    ret.append( make_rule("$ExprAdd    -> $ExprAdd - $ExprMul"   , gram_rule_binop         , &nonterm_symbs) );

    // Comparisons cannot be chained without parentheses
    ret.append( make_rule("$ExprCmp    -> $ExprAdd"              , gram_rule_elt_n0        , &nonterm_symbs) );
    ret.append( make_rule("$ExprCmp    -> $ExprAdd < $ExprAdd"   , gram_rule_binop         , &nonterm_symbs) );
    ret.append( make_rule("$ExprCmp    -> $ExprAdd <= $ExprAdd"  , gram_rule_binop         , &nonterm_symbs) );
    ret.append( make_rule("$ExprCmp    -> $ExprAdd > $ExprAdd"   , gram_rule_binop         , &nonterm_symbs) );
    ret.append( make_rule("$ExprCmp    -> $ExprAdd >= $ExprAdd"  , gram_rule_binop         , &nonterm_symbs) );
    ret.append( make_rule("$ExprCmp    -> $ExprAdd == $ExprAdd"  , gram_rule_binop         , &nonterm_symbs) );
    ret.append( make_rule("$ExprCmp    -> $ExprAdd != $ExprAdd"  , gram_rule_binop         , &nonterm_symbs) );

    // This order is a bit unoptimal, but results in much fewer rules in the parser. Eventually, optimisations in the parser will make the better order better.
    ret.append( make_rule("$ExprLop    -> $ExprCmp"              , gram_rule_elt_n0        , &nonterm_symbs) );
    ret.append( make_rule("$ExprLop    -> $ExprLop || $ExprCmp"  , gram_rule_binop         , &nonterm_symbs) );
    ret.append( make_rule("$ExprLop    -> $ExprLop && $ExprCmp"  , gram_rule_binop         , &nonterm_symbs) );

    ret.append( make_rule("$Expr       -> $ExprLop"              , gram_rule_elt_n0        , &nonterm_symbs) );
    ret.append( make_rule("$Expr       -> $Expr as $Type"        , gram_rule_typecast      , &nonterm_symbs) );
    ret.append( make_rule("$Expr       -> fun ( $FargDecl ) => \
                                  { $InstrList } : $Type"        , gram_rule_lambda        , &nonterm_symbs) );
    ret.append( make_rule("$Expr       -> { $Type @ident : $IdtList }", gram_rule_constr   , &nonterm_symbs) );
    ret.append( make_rule("$Expr       -> { $Type @ident }"      , gram_rule_constr0       , &nonterm_symbs) );

    ret.append( make_rule("$Arglist    -> $Expr , $Arglist"      , gram_rule_list_push_2nd , &nonterm_symbs) );
    ret.append( make_rule("$Arglist    -> $Expr"                 , gram_rule_list_base     , &nonterm_symbs) );
    ret.append( make_rule("$Arglist    ->"                       , gram_rule_list_empty    , &nonterm_symbs) );


    // TODO: add a builtin bool type
    ret.append( make_rule("$TypeAtom   -> void"                  , gram_rule_typ_base      , &nonterm_symbs) );
    ret.append( make_rule("$TypeAtom   -> char"                  , gram_rule_typ_base      , &nonterm_symbs) );
    ret.append( make_rule("$TypeAtom   -> int"                   , gram_rule_typ_base      , &nonterm_symbs) );
    ret.append( make_rule("$TypeAtom   -> bool"                  , gram_rule_typ_base      , &nonterm_symbs) );
    ret.append( make_rule("$TypeAtom   -> @ident"                , gram_rule_typ_base      , &nonterm_symbs) );
    ret.append( make_rule("$TypeAtom   -> typeof ( $Expr )"      , gram_rule_typeof        , &nonterm_symbs) );

    ret.append( make_rule("$TypeNof    -> $TypeAtom"             , gram_rule_elt_n0        , &nonterm_symbs) );
    ret.append( make_rule("$TypeNof    -> $TypeNof *"            , gram_rule_typ_ptr       , &nonterm_symbs) );
    ret.append( make_rule("$TypeNof    -> const $TypeAtom"       , gram_rule_typ_cst       , &nonterm_symbs) );
    ret.append( make_rule("$TypeNof    -> const ( $Type )"       , gram_rule_typ_cstpar    , &nonterm_symbs) );

    ret.append( make_rule("$Type       -> $TypeNof"              , gram_rule_elt_n0        , &nonterm_symbs) );
    ret.append( make_rule("$Type       -> $TypeNof => $Type"     , gram_rule_typ_fptr      , &nonterm_symbs) );


    ret.append( make_rule("$Instr      -> $Decl"                 , gram_rule_instr_decl    , &nonterm_symbs) );
    ret.append( make_rule("$Instr      -> $ExprUnary = $Expr ;"  , gram_rule_instr_assign  , &nonterm_symbs) ); // not using full $Expr creates fewer rules and makes the conflict solver happy
    ret.append( make_rule("$Instr      -> $ExprStru ;"           , gram_rule_instr_fcall   , &nonterm_symbs) );
    ret.append( make_rule("$Instr      -> return ;"              , gram_rule_instr_ret_no  , &nonterm_symbs) );
    ret.append( make_rule("$Instr      -> return $Expr ;"        , gram_rule_instr_ret_smth, &nonterm_symbs) );
    ret.append( make_rule("$Instr      -> while $Expr { $InstrList }" , gram_rule_instr_while, &nonterm_symbs) );
    ret.append( make_rule("$Instr      -> if $Expr { $InstrList } \
                                                        $If_Tail", gram_rule_instr_if     , &nonterm_symbs) );

    ret.append( make_rule("$If_Tail    ->"                       , gram_rule_list_empty   , &nonterm_symbs) );
    ret.append( make_rule("$If_Tail    -> elif $Expr { $InstrList } \
                                                        $If_Tail", gram_rule_instr_elif   , &nonterm_symbs) );
    ret.append( make_rule("$If_Tail    -> else { $InstrList }"   , gram_rule_elt_n2       , &nonterm_symbs) );

    ret.append( make_rule("$Instr      -> match $Expr : $Type with \
                                                    $Match_Tail" , gram_rule_instr_match   , &nonterm_symbs) );

    ret.append( make_rule("$Match_Tail -> | @ident -> \
                                   { $InstrList } $Match_Tail"   , gram_rule_instr_match_tl, &nonterm_symbs) );
    ret.append( make_rule("$Match_Tail -> | @ident ( $IdtList ) -> \
                                   { $InstrList } $Match_Tail"   ,gram_rule_instr_match_tl2, &nonterm_symbs) );
    ret.append( make_rule("$Match_Tail ->"                       , gram_rule_list_empty    , &nonterm_symbs) );
    

    ret.append( make_rule("$InstrList  ->"                       , gram_rule_list_empty    , &nonterm_symbs) );
    ret.append( make_rule("$InstrList  -> $Instr $InstrList"     , gram_rule_list_push_1st , &nonterm_symbs) );


    ret.append( make_rule("$VarDecl    -> $Type @ident"          , gram_rule_vardecl       , &nonterm_symbs) );    
    ret.append( make_rule("$VarDecl    -> $Type @ident = $Expr"  , gram_rule_vardecl_vlue  , &nonterm_symbs) );    

    ret.append( make_rule("$Decl       -> $VarDecl ;"            , gram_rule_elt_n0        , &nonterm_symbs) );    
    ret.append( make_rule("$Decl       -> fun $Type @ident \
                                   ( $FargDecl ) { $InstrList }" , gram_rule_funcdecl      , &nonterm_symbs) );    
    ret.append( make_rule("$Decl       -> fun $Type @ident \
                                   ( $FargDecl ) ;"              , gram_rule_funcprot      , &nonterm_symbs) );    
    ret.append( make_rule("$Decl       -> type < $IdtList > \
                                           @ident { $LocDecls }" , gram_rule_type_templ    , &nonterm_symbs) );    
    ret.append( make_rule("$Decl       -> type @ident { $LocDecls }", gram_rule_type       , &nonterm_symbs) );    
    ret.append( make_rule("$Decl       -> specialize @ident \
                                        < $TargList > as @ident" , gram_rule_specialize    , &nonterm_symbs) );    

    ret.append( make_rule("$LocDecls   ->"                       , gram_rule_locdecl_empty , &nonterm_symbs) );    
    ret.append( make_rule("$LocDecls   -> $Decl $LocDecls"       , gram_rule_locdecl_decl  , &nonterm_symbs) );    
    ret.append( make_rule("$LocDecls   -> static $Decl $LocDecls", gram_rule_decl_static   , &nonterm_symbs) );    
    ret.append( make_rule("$LocDecls   -> @ident ; $LocDecls"    , gram_rule_locdecl_enum  , &nonterm_symbs) );    
    ret.append( make_rule("$LocDecls   -> @ident { $DeclList } ; \
                                                   $LocDecls"    , gram_rule_locdecl_cstr  , &nonterm_symbs) );    

    ret.append( make_rule("$DeclList   ->"                       , gram_rule_list_empty    , &nonterm_symbs) );    
    ret.append( make_rule("$DeclList   -> $Decl $DeclList"       , gram_rule_list_push_1st , &nonterm_symbs) );    

    ret.append( make_rule("$IdtList    -> @ident , $IdtList"     , gram_rule_strlist_push  , &nonterm_symbs) );
    ret.append( make_rule("$IdtList    -> @ident"                , gram_rule_strlist_base  , &nonterm_symbs) );
    ret.append( make_rule("$IdtList    ->"                       , gram_rule_list_empty    , &nonterm_symbs) ); // the function is technically incorrect, but clist_voidptr and string_list are basically identical so it works.

    ret.append( make_rule("$TargList   -> $Type , $TargList"     , gram_rule_list_push_2nd , &nonterm_symbs) );
    ret.append( make_rule("$TargList   -> $Type"                 , gram_rule_list_base     , &nonterm_symbs) );
    ret.append( make_rule("$TargList   ->"                       , gram_rule_list_empty    , &nonterm_symbs) );

    ret.append( make_rule("$FargDecl   -> $VarDecl , $FargDecl"  , gram_rule_list_push_2nd , &nonterm_symbs) );
    ret.append( make_rule("$FargDecl   -> $VarDecl"              , gram_rule_list_base     , &nonterm_symbs) );
    ret.append( make_rule("$FargDecl   ->"                       , gram_rule_list_empty    , &nonterm_symbs) );


    
    ret.append( make_rule("$Prog       ->"                       , gram_rule_list_empty    , &nonterm_symbs) );
    ret.append( make_rule("$Prog       -> $Decl $Prog"           , gram_rule_list_push_1st , &nonterm_symbs) );
    ret.append( make_rule("$Prog       -> $IncDecl $Prog"        , gram_rule_list_push_1st , &nonterm_symbs) );
    ret.append( make_rule("$IncDecl    -> # @include_C @\"string\"", gram_rule_include_c   , &nonterm_symbs) );
    ret.append( make_rule("$Prog       -> #include @\"string\" $Prog", gram_rule_include   , &nonterm_symbs) );

    // printf("rules:\n");
    // for (int i = 0; i < ret.len(); i++) {
    //     ret.ith(i)->print(nonterm_symbs);
    // }
    // gram_rule_t::remove_direct_left_recursion(&ret, &nonterm_symbs);
    gram_rule_t::remove_all_left_recursion(&ret, &nonterm_symbs);
    gram_rule_t::remove_useless_rules(&ret, nonterm_symbs);
    // printf("with left recursion eliminated:\nrules:\n");
    // for (int i = 0; i < ret.len(); i++) {
    //     ret.ith(i)->print(nonterm_symbs);
    // }
    // gram_rule_t::apply_direct_left_factoring(&ret, &nonterm_symbs);
    gram_rule_t::fix_factoring_conflicts(&ret, &nonterm_symbs);
    // gram_rule_t::fuse_identical_nonterms(&ret, &nonterm_symbs);
    // gram_rule_t::remove_useless_rules(&ret, nonterm_symbs);
    // printf("with left factoring applied:\nrules:\n");
    // for (int i = 0; i < ret.len(); i++) {
    //     ret.ith(i)->print(nonterm_symbs);
    // }

    bool ignore_conflicts = false;

    gram_rule_t::gram_symbol_t end = {.kind=gram_rule_t::gram_symbol_t::Exact};
    end.dat.Exact_dat.tok.kind = token::EndOfInput;
    int goal = string_list_find(nonterm_symbs, "Prog");
    prog_table = gram_rule_t::make_parsing_table(ret, nonterm_symbs, goal, end, ignore_conflicts);
    return ret;
}

gram_rule_t::gram_rules parsing_rules = make_rules();

parsing_ast parse_prog(toklist* toks) {
    printf("parsing program\n");
    int goal = string_list_find(nonterm_symbs, "Prog");
    gram_rule_t::gram_symbol_t end = {.kind=gram_rule_t::gram_symbol_t::Exact};
    gram_rule_t::parsing_table table = prog_table;
    end.dat.Exact_dat.tok.kind = token::EndOfInput;
    void* ret_decls = gram_rule_t::parse_with_rules(toks, goal, end, nonterm_symbs, table);
    if (!ret_decls) {
        printf("failed to parse a program\n");
        exit(-1);
    }
    printf("parsed program!\n");
    parsing_ast ret;
    ret.decls = *(parsing_decllist*)ret_decls;
    free(ret_decls);
    return ret;
}

void parser_init() {
    included_files.init();
}

parsing_ast parse(toklist toks) {
    parsing_ast ret = parse_prog(&toks);
    // parse_aux(toks, &ret, &included_files);
    return ret;
}

parsing_ast parse_file(const char* path) {
    toklist l = lex_file(path);
    return parse(l);
}
