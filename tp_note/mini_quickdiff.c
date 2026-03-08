#include "mini_lib.h"

int main(int argc, char* argv[]) {
    // Vérification des arguments
    if (argc < 3) {
        mini_printf("Usage: ./mini_quickdiff <fichier1> <fichier2>\n");
        mini_exit(1);
    }

    // Appel de la fonction définie dans mini_commande.c
    // La fonction doit retourner 0 si identiques, 1 si différents, -1 si erreur
    int result = mini_quickdiff(argv[1], argv[2]);

    if (result == -1) {
        mini_exit(1); // Erreur d'ouverture ou autre
    }

    mini_exit(0);
}