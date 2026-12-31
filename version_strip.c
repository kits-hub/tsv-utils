#include "utils.h"

int main(int argc, char *argv[]){

    int field = 2;

    int c;
    while ((c = getopt(argc, argv, "f:")) >= 0) {
        if (c == 'f') field = atoi(optarg) - 1;
   }

    if ( optind == argc || argc != optind + 1) {
        fprintf(stderr, "\nUsage: version_strip [options] <tsv|->\n\n");
        fprintf(stderr, "Options:\n");
        fprintf(stderr, "  -f INT  collumn, default: [2]\n\n");
        return 1;
    }


    kstream_t  *ks;
    kstring_t   kt  = {0, 0, 0};
    kstring_t   kz  = {0, 0, 0};
 
    int *fields, i, n;
    gzFile     fp;

    fp = strcmp(argv[ optind  ], "-")? gzopen(argv[ optind ], "r") : gzdopen(fileno( stdin ), "r");
    if(fp){
        
        ks = ks_init(fp);
        while( ks_getuntil( ks, '\n', &kt, 0) >=  0){

            if(kt.s[0] == '#'){
                puts(kt.s);
                continue;
            }
 
            fields = ksplit(&kt, '\t', &n);

            if(n < field){
                fprintf(stderr, "[ERR]: Please provide right field number. > [%d]\n", n);
                exit(-1);
            }else if (n == field){
                for (i = kt.l - 1; i >= 0 ; --i){
                    if(kt.s[i] == '.'){
                        kt.s[i] = '\0';
                        break;
                    }
                }
            }else{
                for (i = fields[ field + 1] - 1; i > fields[ field ] ; --i){
                    if(kt.s[i] == '.'){
                        kt.s[i] = '\0';
                        break;
                    }
                }
            }
        
            kz.l = 0;
            for (i = 0; i < n; ++i){
               kputc('\t', &kz);
               kputs(kt.s + fields[i], &kz);
            }

            puts(kz.s + 1);

        }
        ks_destroy(ks);
        gzclose(fp);

    }else{
        fprintf(stderr, "[ERR]: can't open file %s\n", argv[ optind ]);
        exit(1);
    }

    free(kt.s);
    free(kz.s);

    return 0;
}