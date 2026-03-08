#include "mini_lib.h"

int main(int argc, char* argv[]) {
    if (argc < 3) {
        mini_printf("Usage: mini_chmod <mode_octal> <fichier>\n");
        mini_exit(1);
    }
    if (mini_chmod(argv[1], argv[2]) != 0) mini_exit(1);
    mini_exit(0);
}