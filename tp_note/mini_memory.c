
#include <unistd.h>
#include "mini_lib.h"

static void merge_free_blocks(void);
malloc_element *malloc_list = NULL;


void* mini_calloc(int size_element, int number_element){

    void *ptr;
    char *byte_ptr;
    int total_size;
    int aligned_size;
    int i;
    malloc_element *new_element;
    malloc_element *current;
    malloc_element *best_fit = NULL;

    /* Vérification des paramètres */
    if (size_element <= 0 || number_element <= 0) {
        return NULL;
    }

    /* Calcul de la taille totale */
    total_size = size_element * number_element;
    
    /* Vérification du débordement */
    if (total_size / size_element != number_element) {
        return NULL;
    }

    /* Aligner sur 8 octets (modulo 8) */
    aligned_size = total_size;
    if (aligned_size % 8 != 0) {
        aligned_size = ((aligned_size / 8) + 1) * 8;
    }

    /* Chercher la meilleure zone (best fit) */
    current = malloc_list;
    while (current != NULL) {
        if (current->status == 0 && current->size >= aligned_size) {
            if (best_fit == NULL || current->size < best_fit->size) {
                best_fit = current;
                if (current->size == aligned_size) {
                    break;
                }
            }
        }
        current = current->next;
    }
    
    /* Si on a trouvé une zone convenable */
    if (best_fit != NULL) {
        best_fit->status = 1;  /* Marquer comme utilisée */
        ptr = best_fit->f;
        
        /*Fractionner le bloc si la différence est significative */
        int remaining_size = best_fit->size - aligned_size;
        
        /* Si le reste est >= 8 octets (au moins un alignement), créer un nouveau bloc */
        if (remaining_size >= 8) {
            /* Créer un nouveau bloc pour la partie non utilisée */
            malloc_element *split_block = (malloc_element*)sbrk(sizeof(malloc_element));
            if (split_block != (malloc_element*) -1) {
                split_block->f = (char*)ptr + aligned_size;
                split_block->size = remaining_size;
                split_block->status = 0;  /* Libre */
                split_block->next = malloc_list;
                malloc_list = split_block;
                
                /* Mettre à jour la taille du bloc utilisé */
                best_fit->size = aligned_size;
            }
        }
        
        /* Ré-initialiser la mémoire à '\0' */
        byte_ptr = (char*)ptr;
        for (i = 0; i < aligned_size; i++) {
            byte_ptr[i] = '\0';
        }
        
        return ptr;
    }

    /* Aucune zone convenable trouvée : allocation avec sbrk */
    ptr = sbrk(aligned_size);
    
    if (ptr == (void*) -1) {
        return NULL;
    }

    /* Initialisation de la mémoire avec '\0' */
    byte_ptr = (char*)ptr;
    for (i = 0; i < aligned_size; i++) {
        byte_ptr[i] = '\0';
    }

    /* Allocation de la structure malloc_element */
    new_element = (malloc_element*)sbrk(sizeof(malloc_element));
    if (new_element == (malloc_element*) -1) {
        return ptr;
    }

    /* Initialisation de la structure malloc_element */
    new_element->f = ptr;
    new_element->size = aligned_size;
    new_element->status = 1;  /* 1 = utilisé */
    new_element->next = malloc_list;

    malloc_list = new_element;

    return ptr;
}

void mini_free(void* ptr){

    malloc_element *current = malloc_list;
    

    /* Parcours de la liste pour trouver l'élément correspondant */
    while (current != NULL) {
        if (current->f == ptr) {
            current->status = 0;  /* Marquer comme libre */
            
            /* NOUVEAU : Fusionner les zones contiguës libres */
            merge_free_blocks();
            return;
        }
        current = current->next;
    }
}

/* NOUVELLE FONCTION : Fusionne les blocs mémoire libres contigus */
static void merge_free_blocks(void) {
    malloc_element *current = malloc_list;
    malloc_element *next;
    
    while (current != NULL) {
        /* Si le bloc actuel est libre */
        if (current->status == 0) {
            next = current->next;
            
            /* Parcourir les blocs suivants pour trouver des blocs contigus */
            while (next != NULL) {
                /* Vérifier si le bloc suivant est contigu et libre */
                char* current_end = (char*)current->f + current->size;
                
                if (next->status == 0 && (void*)current_end == next->f) {
                    
                    current->size += next->size;
                    
                    
                    current->next = next->next;
                    next = current->next;
                    
                    /* Note: next ne peut pas être libéré car il a été 
                       alloué avec sbrk. On le laisse orphelin. */
                } else {
                    next = next->next;
                }
            }
        }
        current = current->next;
    }
}

void mini_exit(int status){

    file_list_element* current = open_files_list;

    // Parcourir la liste de tous les fichiers ouverts pour les flusher avant de terminer
    while (current != NULL) {
        if (current->file != NULL) {
            mini_fflush(current->file);
        }
        current = current->next;
    }
    /* Vider le buffer de mini_printf s'il contient des données */
    if (ind > 0 && buffer != NULL) {
        write(1, buffer, ind);
        ind = 0;
    }
    
    /* Terminer le processus */
    _exit(status);
}

void* mini_realloc(void* ptr, int new_size) {
    malloc_element *current;
    void *new_ptr;
    int old_size;
    int copy_size;
    char *src, *dst;
    int i;
    
    /* Si ptr est NULL, comportement identique à mini_calloc */
    if (ptr == NULL) {
        return mini_calloc(1, new_size);
    }
    
    /* Si new_size est 0, comportement identique à mini_free */
    if (new_size <= 0) {
        mini_free(ptr);
        return NULL;
    }
    
    /* Aligner new_size sur 8 octets */
    if (new_size % 8 != 0) {
        new_size = ((new_size / 8) + 1) * 8;
    }
    
    /* Trouver le bloc correspondant à ptr */
    current = malloc_list;
    while (current != NULL) {
        if (current->f == ptr && current->status == 1) {
            old_size = current->size;
            
            /* Si la taille actuelle suffit, ne rien faire */
            if (old_size >= new_size) {
                return ptr;
            }
            
            /* Sinon, allouer un nouveau bloc */
            new_ptr = mini_calloc(1, new_size);
            if (new_ptr == NULL) {
                return NULL;
            }
            
            /* Copier l'ancien contenu */
            copy_size = (old_size < new_size) ? old_size : new_size;
            src = (char*)ptr;
            dst = (char*)new_ptr;
            
            for (i = 0; i < copy_size; i++) {
                dst[i] = src[i];
            }
            
            /* Libérer l'ancien bloc */
            mini_free(ptr);
            
            return new_ptr;
        }
        current = current->next;
    }
    
    /* ptr n'a pas été trouvé dans la liste */
    return NULL;
}