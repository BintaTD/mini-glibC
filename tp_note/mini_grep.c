#include "mini_lib.h"

int main(int argc, char* argv[]) {
    if (argc < 3) {
        mini_printf("Usage: mini_grep <mot> <fichier>\n");
        mini_exit(1);
    }
    // Appelle la fonction de mini_commande.c
    mini_grep(argv[1], argv[2]); 
    mini_exit(0);
}