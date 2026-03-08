//implémenter cp en utilisant les appels systeme
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 1

int main(int argc, char *argv[]) {
    int fd_source, fd_dest;
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source> <destination>\n", argv[0]);
        return 1;
    }
    
    // Ouvrir le fichier source en lecture
    fd_source = open(argv[1], O_RDONLY);
    if (fd_source == -1) {
        perror("Erreur ouverture source");
        return 1;
    }
    
    // Ouvrir ou créer le fichier destination en écriture
    fd_dest = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_dest == -1) {
        perror("Erreur ouverture destination");
        close(fd_source);
        return 1;
    }
    
    // Copier le contenu
    while ((bytes_read = read(fd_source, buffer, BUFFER_SIZE)) > 0) {
        if (write(fd_dest, buffer, bytes_read) != bytes_read) {
            perror("Erreur écriture");
            close(fd_source);
            close(fd_dest);
            return 1;
        }
    }
    
    if (bytes_read == -1) {
        perror("Erreur lecture");
    }
    
    // Fermer les fichiers
    close(fd_source);
    close(fd_dest);
    
    return 0;
}