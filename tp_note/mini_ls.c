#include "mini_lib.h"

int main(int argc, char* argv[]) {
    char* path = (argc > 1) ? argv[1] : ".";
    mini_ls(path);
    mini_exit(0);
}