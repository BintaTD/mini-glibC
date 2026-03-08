#include <unistd.h>
#include "mini_lib.h"
#include <fcntl.h>

#define IOBUFFER_SIZE  2048
file_list_element* open_files_list = NULL;

MYFILE* mini_fopen(char* file, char mode){

    int flags = 0;
    
    switch(mode) {
        case 'r':
            flags = O_RDONLY;
            break;
        case 'w':
            flags = O_WRONLY | O_CREAT | O_TRUNC;
            break;
        case 'b':
            flags = O_RDWR | O_CREAT;
            break;
        case 'a':
            flags = O_WRONLY | O_CREAT | O_APPEND;
            break;
        default:
            return NULL;
    }
    
    int fd = open(file, flags, 0644);
    if (fd < 0) {
        return NULL;
    }
    
    MYFILE* f = (MYFILE*)mini_calloc(sizeof(MYFILE), 1);
    if (f == NULL) {
        close(fd);
        return NULL;
    }
    
    f->fd = fd;
    f->buffer_read = NULL;
    f->buffer_write = NULL;
    f->ind_read = -1;
    f->ind_write = -1;

    file_list_element* new_element = (file_list_element*)mini_calloc(sizeof(file_list_element), 1);
    if (new_element != NULL) {
        new_element->file = f;
        new_element->next = open_files_list;
        open_files_list = new_element;
    }
    
    return f;
}

int mini_fread(void* buffer,int size_element, int number_element, MYFILE* file){
        
    if (file == NULL) return -1;
    
    // Initialiser le buffer de lecture au premier appel
    if (file->ind_read == -1) {
        file->buffer_read = mini_calloc(1, IOBUFFER_SIZE);
        if (file->buffer_read == NULL) return -1;
        file->ind_read = IOBUFFER_SIZE; // Force la lecture
    }
    
    int total_size = size_element * number_element;
    char* buf = (char*)buffer;
    int copied = 0;
    
    while (copied < total_size) {
        // Lire un nouveau bloc si nécessaire
        if (file->ind_read >= IOBUFFER_SIZE) {
            int n = read(file->fd, file->buffer_read, IOBUFFER_SIZE);
            if (n <= 0) break;
            file->ind_read = 0;
        }
        
        // Copier depuis le buffer
        char* read_buf = (char*)file->buffer_read;
        buf[copied++] = read_buf[file->ind_read++];
    }
    
    return copied;
}

int mini_fwrite(void* buffer, int size_element, int number_element, MYFILE* file) {
    if (file == NULL) return -1;
    
    // Initialiser le buffer d'écriture au premier appel
    if (file->ind_write == -1) {
        file->buffer_write = mini_calloc(1, IOBUFFER_SIZE);
        if (file->buffer_write == NULL) return -1;
        file->ind_write = 0;
    }
    
    int total_size = size_element * number_element;
    char* buf = (char*)buffer;
    char* write_buf = (char*)file->buffer_write;
    
    for (int i = 0; i < total_size; i++) {
        write_buf[file->ind_write++] = buf[i];
        
        // Flush si le buffer est plein
        if (file->ind_write >= IOBUFFER_SIZE) {
            if (write(file->fd, file->buffer_write, IOBUFFER_SIZE) < 0) {
                return -1;
            }
            file->ind_write = 0;
        }
    }
    
    return total_size;
}

int mini_fflush(MYFILE* file) {
    if (file == NULL || file->ind_write <= 0) return 0;
    
    int n = write(file->fd, file->buffer_write, file->ind_write);
    if (n < 0) return -1;
    
    file->ind_write = 0;
    return n;
}

int mini_fclose(MYFILE* file) {

    if (file == NULL){
        return -1;
    } 
    
    mini_fflush(file);
    
    
    file_list_element* current = open_files_list;
    file_list_element* previous = NULL;
    
    while (current != NULL) {
        if (current->file == file) {
            /* Trouvé, retirer de la liste */
            if (previous == NULL) {
                /* Premier élément de la liste */
                open_files_list = current->next;
            } else {
                previous->next = current->next;
            }
            mini_free(current);
            break;
        }
        previous = current;
        current = current->next;
    }
    
    /* Fermer le fichier et libérer les ressources */
    int ret = close(file->fd);
    mini_free(file->buffer_read);
    mini_free(file->buffer_write);
    mini_free(file);
    
    return ret;
}

int mini_fgetc(MYFILE* file) {
    char c;
    int n = mini_fread(&c, 1, 1, file);
    if (n <= 0){ 
        return -1;
    }
    return (int)c;
}

int mini_fputc(MYFILE* file, char c) {
    int n= mini_fwrite(&c, 1, 1, file);
    if (n <= 0){
        return -1;
    }
    return (int)c;
}

