#include "utils.h"

int best_hit_main(int argc, char const *argv[]){

    if(argc != 2) {
        fprintf(stderr, "\nUsage: tsv-utils best_hit <blast|->\n\n");
        exit(1);
    }

    gzFile fp;
    fp = strcmp(argv[1], "-")? gzopen(argv[1], "r") : gzdopen(fileno(stdin), "r");
    if (fp) {

        kstream_t *ks;
        ks = ks_init(fp);

        kstring_t kt = {0, 0, 0};

        char *p, init[1024];
        int  l;

        while( ks_getuntil( ks, '\n', &kt, 0) >=  0){
            
            if(kt.l == 0 || kt.s[0] == '#'){ puts(kt.s); continue;}

            ks_tokaux_t aux;
            p = kstrtok(kt.s, "\t", &aux);
            l = aux.p - p;

            if( strncmp(kt.s, init, l) == 0 && init[l] == '\0') continue;
            memcpy(init, kt.s, l); init[l] = '\0';
            puts(kt.s);

       }

       free(kt.s);
       ks_destroy(ks);
       gzclose(fp);
    }

    return 0;
}
