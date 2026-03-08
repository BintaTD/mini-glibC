// Pour mini_rmdir.c
#include "mini_lib.h"
int main(int argc, char* argv[]) {
    if (argc < 2) { mini_printf("Usage: mini_rmdir <repertoire>\n"); mini_exit(1); }
    if (mini_rmdir(argv[1]) != 0) mini_exit(1);
    mini_exit(0);
}