// Pour mini_rm.c
#include "mini_lib.h"
int main(int argc, char* argv[]) {
    if (argc < 2) { mini_printf("Usage: mini_rm <fichier>\n"); mini_exit(1); }
    if (mini_rm(argv[1]) != 0) mini_exit(1);
    mini_exit(0);
}