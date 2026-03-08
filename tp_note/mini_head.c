#include "mini_lib.h"

int main(int argc, char* argv[]) {
    if (argc < 4 || mini_strcmp(argv[1], "-n") != 0) {
        mini_printf("Usage: mini_head -n <N> <fichier>\n"); 
        mini_exit(1);
    }
    int n = mini_atoi(argv[2]); 
    mini_head(argv[3], n); 
    mini_exit(0);
}