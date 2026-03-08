#include "mini_lib.h"


int main(int argc, char* argv[]) {
    /* Vérification du nombre d'arguments */
    if (argc != 3) {
        mini_printf("Usage: ");
        mini_printf(argv[0]);
        mini_printf(" <source> <destination>\n");
        mini_exit(1);
    }

    mini_printf("Copie en cours : ");
    mini_printf(argv[1]);
    mini_printf(" -> ");
    mini_printf(argv[2]);
    mini_printf("\n");

    /* Appel de la fonction mini_cp définie dans mini_commande.c  */
    int result = mini_cp(argv[1], argv[2]);

    if (result < 0) {
        /* Gestion d'erreur via mini_perror [cite: 67] */
        mini_perror("Erreur lors de la copie");
        mini_exit(1);
    }

    /* Affichage du succès avec le nombre d'octets copiés */
    mini_printf("Succès ! ");
    char size_str[20];
    int_to_string(result, size_str);
    mini_printf(size_str);
    mini_printf(" octets copiés.\n");

    /* Terminaison propre vidant les buffers  */
    mini_exit(0);
    return 0;
}