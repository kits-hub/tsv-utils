#include "utils.h"

static unsigned int underscore[] = {
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  0,  0,  0,  0,  0,  0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  0,  0,  0,  0,  0,  0,
      1,   1,   1,   1,   1,   1,   1,   1,   1,   1,  1,  1,  1,  0,  1,  1,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  1,  1,  1,  1,  1,  1,
      1,   0,   0,   0,   0,   0,   0,   0,   0,   0,  0,  0,  0,  0,  0,  0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  0,  1,  1,  1,  1,  0,
      1,   0,   0,   0,   0,   0,   0,   0,   0,   0,  0,  0,  0,  0,  0,  0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  0,  1,  1,  1,  1,  0,
};

int main(int argc, char *argv[]){

    int replace = 0;
    int strip   = 0;

    int c;
    while ((c = getopt(argc, argv, "rs:")) >= 0) {
        if(c == 'r')      replace = 1;
        else if(c == 's') strip = atoi(optarg);
    }

    if ( optind == argc || argc != optind + 1) {

        fprintf(stderr, "\n");
        fprintf(stderr, "Usage: simplify [options] <tsv>\n\n");
        fprintf(stderr, "Options:\n");
        fprintf(stderr, "  -r BOOL    replace mode.\n");
        fprintf(stderr, "  -s INT     strip mode.\n\n");
        return 1;
    }

    kstream_t   *ks;
    char        *p;
    int         width;
    gzFile      fp;
    fp = strcmp(argv[ optind ], "-")? gzopen(argv[ optind ], "r") : gzdopen(fileno(stdin), "r");
    if (fp) {

        int *fields, n, i;

        ks = ks_init(fp);
        kstring_t kt = {0, 0, 0};

        while( ks_getuntil( ks, '\n', &kt, 0) >=  0){

            if(kt.s[0] == '#'){
                printf("%s\n", kt.s);
                continue;
            }

            fields = ksplit(&kt, '\t', &n);
            width  = (n == 1) ?  kt.l : fields[1] - 1;

            if( replace == 1 ){
                for (i = 0; i < width; ++i){
                    if( underscore[ kt.s[i] ] == 1 ) kt.s[i] = '_';
                }
            }else if( strip ){
                if(width > strip) kt.s[ strip ] = '\0';
            }else{
                p = strchr(kt.s, ' ');
                if(p != NULL) kt.s[ p - kt.s ] = '\0';
            }
            printf("%s", kt.s);

            for (i = 1; i < n; ++i){
                printf("\t%s", kt.s + fields[i]);
            }
            printf("\n");


        }
        ks_destroy(ks);
        gzclose(fp);
        free(kt.s);
    }else{
        fprintf(stderr, "[ERR]: can't open %s file.\n", argv[ optind ]);
        exit(-1);
    }
    return 0;
}
