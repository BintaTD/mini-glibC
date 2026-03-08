#include "mini_lib.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        mini_printf("Usage: mini_wc <file>\n");
        mini_exit(1);
    }
    mini_wc(argv[1]);
    mini_exit(0);
}