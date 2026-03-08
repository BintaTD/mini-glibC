#include "mini_lib.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        mini_printf("Usage: mini_cat <file>\n");
        mini_exit(1);
    }
    if (mini_cat(argv[1]) != 0) mini_exit(1);
    mini_exit(0);
}