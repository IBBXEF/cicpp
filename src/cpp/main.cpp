
#include "parser.cpp"


int main(int argc, char const *argv[])
{
    if (argc < 2) {
        printf("usage: main FILE [-o out_file]\n");
        return -1;
    }
    

    printf("%s\n", argv[1]);
    
    toklist toks = lex_file(argv[1]);
    
    parser_init();
    parsing_ast a = parse(toks);

    if (argc >= 4 && !strcmp(argv[argc-2], "-o")) {
        FILE* fptr = fopen(argv[argc-1], "w");
        if (!fptr) {
            printf("cannot open destination file\n");
        }
        c_ast ca = parsing_ast_to_c_ast(a);
        ca.print_to_file(fptr);
    }

    return 0;
}

