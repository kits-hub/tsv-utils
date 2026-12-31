#include "utils.h"
#include "kvec.h"

int comb_main(int argc, char *argv[]){

    if ( optind == argc || argc != optind + 2) {
        fprintf(stderr, "\nUsage: tsv-utils comb <tsv> <list>\n\n");
        exit(1);
    }

    int i, num;

    kstream_t  *ks;
    kstring_t  kt  = {0, 0, 0};

    kvec_t( char* ) vs;
    kv_init(vs);
    
    gzFile  fp;
    fp = strcmp(argv[ optind + 1], "-")? gzopen(argv[optind + 1], "r") : gzdopen(fileno(stdin), "r"); 
    if( fp ){
        
        ks = ks_init(fp);
        while( ks_getuntil( ks, '\n', &kt, 0) >=  0) kv_push( char *, vs, strdup(kt.s) );
        
        ks_destroy(ks);
        gzclose(fp);
    }else{
        fprintf(stderr, "[ERR]: can't open file %s\n", argv[optind + 1]);
        exit(1);
    }
    
    num = kv_size(vs);
    if( num == 0) return 0;
    
    fp = strcmp(argv[optind], "-")? gzopen(argv[optind], "r") : gzdopen(fileno(stdin), "r"); 
    if( fp ){
        
        ks  = ks_init(fp);
        while( ks_getuntil( ks, '\n', &kt, 0) >=  0){
            
            if(kt.l == 0) continue;
            for (i = 0; i < num; ++i) printf("%s\t%s\n", kt.s, kv_A(vs, i));
            
        }
        
        gzclose(fp);
        ks_destroy(ks);

    }else{
        fprintf(stderr, "[ERR]: can't open file %s\n", argv[optind]);
        exit(1);
    }

    for (i = 0; i < num; ++i) free(kv_A(vs, i));
    
    free(kt.s);
    kv_destroy(vs);
    return 0;
}
