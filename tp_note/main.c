#include <unistd.h>
#include <fcntl.h>
#include "mini_lib.h"
#include <sys/time.h>

void test_calloc(){
    mini_printf("====Test Mini Calloc====\n");
    int *arr = (int*) mini_calloc(sizeof(int), 5);
    if (arr == NULL) {
        mini_printf("Échec de l'allocation mémoire\n");
        return;
    }
    for (int i = 0; i < 5; i++) {
        if (arr[i] != 0) {
            mini_printf("Échec : mémoire non initialisée à zéro\n");
            return;
        }
    }
    mini_printf("Succès : mémoire allouée et initialisée à zéro\n");
    mini_printf("\n");
    mini_free(arr);
}

void test_free(){
    mini_printf("====Test Mini Free====\n");
    char *str = (char*) mini_calloc(sizeof(char), 20);
    if (str == NULL) {
        mini_printf("Échec de l'allocation mémoire\n");
        return;
    }
    mini_strcpy("Bonjour le monde!", str);
    mini_printf("Avant free: ");
    mini_printf(str);
    mini_printf("\n");
    mini_free(str);
    mini_printf("Après free: Mémoire libérée\n");
    mini_printf("\n");
}

void test_printf(){
    mini_printf("====Test Mini Printf====\n");
    mini_printf("Bonjour, ceci est un test de mini_printf.\n");
    mini_printf("Affichage de plusieurs lignes.\n");
    mini_printf("Fin du test de mini_printf.\n");
    mini_printf("\n");
}

void test_scanf(){
    mini_printf("====Test Mini Scanf====\n");
    char input_buffer[100];
    mini_printf("Veuillez entrer une chaîne de caractères : \n");
    int res = mini_scanf(input_buffer, 100);
    if (res < 0) {
        mini_printf("Échec de la lecture de l'entrée.\n");
        return;
    }
    mini_printf("Vous avez entré : ");
    mini_printf(input_buffer);
    mini_printf("\n\n");
}

void test_strlen(){
    mini_printf("====Test Mini Strlen====\n");
    char *test_str = "Bonjour";
    int len = mini_strlen(test_str);
    mini_printf("La longueur de la chaîne 'Bonjour' est : ");
    char len_str[10];
    int i = 0;
    if (len == 0) {
        len_str[i++] = '0';
    } else {
        int tmp = len;
        int digits[10];
        int num_digits = 0;
        while (tmp > 0) {
            digits[num_digits++] = tmp % 10;
            tmp /= 10;
        }
        while (num_digits > 0) {
            len_str[i++] = '0' + digits[--num_digits];
        }
    }
    len_str[i] = '\0';
    mini_printf(len_str);
    mini_printf("\n\n");
}

void test_strcmp(){
    mini_printf("====Test Mini Strcmp====\n");
    char *str1 = "abc";
    char *str2 = "abc";
    char *str3 = "abd";
    int res1 = mini_strcmp(str1, str2);
    int res2 = mini_strcmp(str1, str3);
    mini_printf("Comparaison de 'abc' et 'abc' : ");
    if (res1 == 0) {
        mini_printf("Identiques\n");
    } else {
        mini_printf("Différents\n");
    }
    mini_printf("Comparaison de 'abc' et 'abd' : ");
    if (res2 < 0) {
        mini_printf("'abc' est inférieur à 'abd'\n");
    } else if (res2 > 0) {
        mini_printf("'abc' est supérieur à 'abd'\n");
    } else {
        mini_printf("Identiques\n");
    }
    mini_printf("\n");
}

void test_strcpy(){
    mini_printf("====Test Mini Strcpy====\n");
    char source[] = "Bonjour le monde!";
    char destination[50];
    mini_strcpy(source, destination);
    mini_printf("Chaîne source : ");
    mini_printf(source);
    mini_printf("\nChaîne copiée : ");
    mini_printf(destination);
    mini_printf("\n\n");
}

void test_perror(){
    mini_printf("====Test Mini Perror====\n");
    int fd = open("fichier_inexistant.txt", O_RDONLY);
    if (fd < 0) {
        mini_perror("Erreur lors de l'ouverture du fichier");
    } else {
        close(fd);
    }
    mini_printf("\n");
}

void test_io(void) {
    mini_printf("=== Test Entrées/Sorties ===\n");
    
    // Test file creation and writing
    mini_printf("Creating test file...\n");
    MYFILE* f = mini_fopen("test_file.txt", 'w');
    if (f == NULL) {
        mini_perror("fopen");
        return;
    }
    
    char* data = "This is a test file.\nLine 2 hello\nLine 3 Hola todos\n";
    mini_fwrite(data, 1, mini_strlen(data), f);
    mini_fclose(f);
    mini_printf("File written successfully\n");
    
    // Test file reading
    mini_printf("Reading test file...\n");
    f = mini_fopen("test_file.txt", 'r');
    if (f == NULL) {
        mini_perror("fopen");
        return;
    }
    
    char buffer[100];
    int n = mini_fread(buffer, 1, 99, f);
    buffer[n] = '\0';
    
    mini_printf("File content:\n");
    mini_printf(buffer);
    mini_printf("\n");
    
    mini_fclose(f);
    mini_printf("\n");
}

void test_fgetc_fputc(void) {
    mini_printf("=== Test fgetc/fputc ===\n");
    
    // Create a file with fputc
    MYFILE* f = mini_fopen("test_char.txt", 'w');
    if (f != NULL) {
        char* msg = "Test fgetc/fputc.";
        for (int i = 0; msg[i] != '\0'; i++) {
            mini_fputc(f, msg[i]);
        }
        mini_fclose(f);
        mini_printf("Written with fputc.\n");
    }
    
    // Read with fgetc
    f = mini_fopen("test_char.txt", 'r');
    if (f != NULL) {
        mini_printf("Read with fgetc: ");
        int c;
        char str[2];
        str[1] = '\0';
        while ((c = mini_fgetc(f)) != -1) {
            str[0] = (char)c;
            mini_printf(str);
        }
        mini_printf("\n");
        mini_fclose(f);
    }
    
    mini_printf("\n");
}

void test_touch(){
    mini_printf("=== Test mini_touch ===\n");
    int res = mini_touch("new_file.txt");
    if (res == 0) {
        mini_printf("File 'new_file.txt' created successfully.\n");
    
        MYFILE* f = mini_fopen("test_file.txt", 'w');
        if (f != NULL) {
            char* content = "Hello World\nThis is a test\nLine 3\n";
            mini_fwrite(content, 1, mini_strlen(content), f);
            mini_fclose(f);
        }
    } else {
        mini_printf("Failed to create 'new_file.txt'.\n");
    }
    mini_printf("\n");
}

void test_cp(){
    mini_printf("=== Test mini_cp ===\n");
    int res = mini_cp("test_file.txt", "copy_of_test_file.txt");
    if (res >= 0) {
        mini_printf("File copied successfully.\n");
    } else {
        mini_printf("Failed to copy file.\n");
    }
    mini_printf("\n");
}

void test_echo(){
    mini_printf("=== Test mini_echo ===\n");
    mini_echo("Hello, Mini Echo!");
    mini_printf("\n");
}

void test_cat(){
    mini_printf("=== Test mini_cat ===\n");
    mini_cat("test_file.txt");
    mini_printf("\n");
}

void test_head(){
    mini_printf("=== Test mini_head ===\n");
    mini_head("test_file.txt", 2);
    mini_printf("\n");
}
void test_tail(){
    mini_printf("=== Test mini_tail ===\n");
    mini_tail("test_file.txt", 2);
    mini_printf("\n");
}
void test_grep(){
    mini_printf("=== Test mini_grep ===\n");
    char* search = "Line";
    mini_printf("Recherche de '");
    mini_printf(search);
    mini_printf("' :\n");

    int result = mini_grep(search, "test_file.txt");
    
    /* Affichage dynamique du résultat */
    mini_printf("Resultat : ");
    char count_str[10];
    int_to_string(result, count_str);
    mini_printf(count_str);
    mini_printf(" correspondance(s) trouvee(s)\n");

    /* Validation logique */
    if (result >= 0) {
        mini_printf("✓ Test execute avec succes\n");
    } else {
        mini_printf("✗ Erreur lors de l'ouverture du fichier\n");
    }
    mini_printf("\n");
}
void test_wc(){
    mini_printf("=== Test mini_wc Détaillé ===\n");
    mini_wc("test_file.txt");
}
void test_clean(){
    mini_printf("=== Test mini_clean ===\n");
    mini_clean("test_file.txt");
    mini_printf("File cleaned.\n\n");
}   

void test_ls(){
    mini_printf("=== Test mini_ls ===\n");
    mini_ls(".");
    mini_printf("\n");
}

void test_exit_flush(){
    mini_printf("=== Test Exit Flush ===\n");
    
    /* Ouvrir un fichier et écrire sans flusher explicitement */
    MYFILE* f = mini_fopen("test_exit_flush.txt", 'w');
    if (f != NULL) {
        char* data = "This should be written even without explicit flush";
        mini_fwrite(data, 1, mini_strlen(data), f);
        /* NE PAS fermer le fichier volontairement */
        /* mini_fclose(f); */
    }
    
    mini_printf("Exiting without closing file...\n");
    mini_exit(0);  /* Le fichier devrait être flusher automatiquement */
}

void test_chmod(){
    mini_printf("=== Test mini_chmod ===\n");
    
    /* Créer un fichier test */
    MYFILE* f = mini_fopen("test_chmod.txt", 'w');
    if (f != NULL) {
        mini_fwrite("Test chmod", 1, 10, f);
        mini_fclose(f);
    }
    
    /* Changer les permissions à 644 */
    int res = mini_chmod("644", "test_chmod.txt");
    if (res == 0) {
        mini_printf("Permissions changed to 644 successfully.\n");
    } else {
        mini_printf("Failed to change permissions.\n");
    }
    
    /* Tester avec des permissions invalides */
    res = mini_chmod("999", "test_chmod.txt");
    if (res != 0) {
        mini_printf("Invalid permissions correctly rejected.\n");
    }
    
    mini_printf("\n");
}

void test_ln(){
    mini_printf("=== Test mini_ln ===\n");
    
    /* Créer un fichier source */
    MYFILE* f = mini_fopen("test_source.txt", 'w');
    if (f != NULL) {
        mini_fwrite("Source file content", 1, 19, f);
        mini_fclose(f);
    }
    
    /* Créer un lien symbolique */
    int res = mini_ln("test_source.txt", "test_link.txt");
    if (res == 0) {
        mini_printf("Symbolic link created successfully.\n");
        
        /* Vérifier le lien en lisant via le lien */
        MYFILE* lf = mini_fopen("test_link.txt", 'r');
        if (lf != NULL) {
            char buffer[50];
            int n = mini_fread(buffer, 1, 49, lf);
            buffer[n] = '\0';
            mini_printf("Content via link: ");
            mini_printf(buffer);
            mini_printf("\n");
            mini_fclose(lf);
        }
    } else {
        mini_printf("Failed to create symbolic link.\n");
    }
    
    mini_printf("\n");
}

void test_quickdiff(){
    mini_printf("=== Test mini_quickdiff ===\n");
    
    /* Créer deux fichiers différents */
    MYFILE* f1 = mini_fopen("test_diff1.txt", 'w');
    if (f1 != NULL) {
        char* content1 = "Line 1\nLine 2\nLine 3\n";
        mini_fwrite(content1, 1, mini_strlen(content1), f1);
        mini_fclose(f1);
    }
    
    MYFILE* f2 = mini_fopen("test_diff2.txt", 'w');
    if (f2 != NULL) {
        char* content2 = "Line 1\nLine 2 modified\nLine 3\nLine 4\n";
        mini_fwrite(content2, 1, mini_strlen(content2), f2);
        mini_fclose(f2);
    }
    
    /* Comparer les fichiers */
    int diff_count = mini_quickdiff("test_diff1.txt", "test_diff2.txt");
    
    char count_str[20];
    /* Conversion simple de diff_count en chaîne */
    int i = 0;
    if (diff_count == 0) {
        count_str[0] = '0';
        count_str[1] = '\0';
    } else {
        int tmp = diff_count;
        int digits[20];
        int num_digits = 0;
        while (tmp > 0) {
            digits[num_digits++] = tmp % 10;
            tmp /= 10;
        }
        while (num_digits > 0) {
            count_str[i++] = '0' + digits[--num_digits];
        }
        count_str[i] = '\0';
    }
    
    mini_printf("Number of different lines: ");
    mini_printf(count_str);
    mini_printf("\n\n");
}

void test_mkdir_rmdir(){
    mini_printf("=== Test mini_mkdir & mini_rmdir ===\n");
    
    /* Créer un répertoire */
    int res = mini_mkdir("test_directory");
    if (res == 0) {
        mini_printf("Directory 'test_directory' created successfully.\n");
    } else {
        mini_printf("Failed to create directory.\n");
    }
    
    /* Supprimer le répertoire */
    res = mini_rmdir("test_directory");
    if (res == 0) {
        mini_printf("Directory 'test_directory' removed successfully.\n");
    } else {
        mini_printf("Failed to remove directory.\n");
    }
    
    mini_printf("\n");
}

void test_mv(){
    mini_printf("=== Test mini_mv ===\n");
    
    /* Créer un fichier à déplacer */
    MYFILE* f = mini_fopen("test_move_source.txt", 'w');
    if (f != NULL) {
        mini_fwrite("File to move", 1, 12, f);
        mini_fclose(f);
    }
    
    /* Déplacer le fichier */
    int res = mini_mv("test_move_source.txt", "test_move_dest.txt");
    if (res == 0) {
        mini_printf("File moved successfully.\n");
        
        /* Vérifier que le fichier destination existe */
        MYFILE* dest = mini_fopen("test_move_dest.txt", 'r');
        if (dest != NULL) {
            mini_printf("Destination file exists.\n");
            mini_fclose(dest);
        }
        
        /* Vérifier que la source n'existe plus */
        MYFILE* src = mini_fopen("test_move_source.txt", 'r');
        if (src == NULL) {
            mini_printf("Source file no longer exists (correct).\n");
        } else {
            mini_fclose(src);
        }
    } else {
        mini_printf("Failed to move file.\n");
    }
    
    mini_printf("\n");
}

void test_rm(){
    mini_printf("=== Test mini_rm ===\n");
    
    /* Créer un fichier à supprimer */
    MYFILE* f = mini_fopen("test_remove.txt", 'w');
    if (f != NULL) {
        mini_fwrite("To be deleted", 1, 13, f);
        mini_fclose(f);
    }
    
    /* Supprimer le fichier */
    int res = mini_rm("test_remove.txt");
    if (res == 0) {
        mini_printf("File removed successfully.\n");
        
        /* Vérifier que le fichier n'existe plus */
        MYFILE* check = mini_fopen("test_remove.txt", 'r');
        if (check == NULL) {
            mini_printf("File no longer exists (correct).\n");
        } else {
            mini_printf("Error: file still exists!\n");
            mini_fclose(check);
        }
    } else {
        mini_printf("Failed to remove file.\n");
    }
    
    mini_printf("\n");
}

void test_getenv_setenv(){
    mini_printf("=== Test mini_getenv & mini_setenv ===\n");
    
    /* Tester getenv avec une variable existante */
    char* home = mini_getenv("HOME");
    if (home != NULL) {
        mini_printf("HOME = ");
        mini_printf(home);
        mini_printf("\n");
    } else {
        mini_printf("HOME not found\n");
    }
    
    /* Test 1 : Ajouter une nouvelle variable */
    int res = mini_setenv("TEST_VAR=HelloWorld");
    if (res == 0) {
        mini_printf("TEST_VAR set successfully.\n");
        
        /* Récupérer la variable */
        char* test_var = mini_getenv("TEST_VAR");
        if (test_var != NULL) {
            mini_printf("TEST_VAR = ");
            mini_printf(test_var);
            mini_printf("\n");
            
            /* Vérifier la valeur */
            if (mini_strcmp(test_var, "HelloWorld") == 0) {
                mini_printf("✓ Valeur correcte\n");
            } else {
                mini_printf("✗ Valeur incorrecte\n");
            }
        }
    } else {
        mini_printf("Failed to set TEST_VAR.\n");
    }
    
    /* Test 2 : Modifier une variable existante */
    res = mini_setenv("TEST_VAR=NewValue");
    if (res == 0) {
        mini_printf("TEST_VAR modified successfully.\n");
        
        char* test_var = mini_getenv("TEST_VAR");
        if (test_var != NULL) {
            mini_printf("TEST_VAR = ");
            mini_printf(test_var);
            mini_printf("\n");
            
            if (mini_strcmp(test_var, "NewValue") == 0) {
                mini_printf("✓ Modification réussie\n");
            } else {
                mini_printf("✗ Modification échouée\n");
            }
        }
    }
    
    mini_printf("\n");
}


void test_realloc() {
    mini_printf("=== Test mini_realloc ===\n");
    
    /* Allouer un petit buffer */
    int* arr = (int*)mini_calloc(sizeof(int), 5);
    if (arr == NULL) {
        mini_printf("Échec allocation\n");
        return;
    }
    
    /* Remplir avec des valeurs */
    for (int i = 0; i < 5; i++) {
        arr[i] = i + 1;
    }
    
    mini_printf("Avant realloc: ");
    for (int i = 0; i < 5; i++) {
        char num[10];
        num[0] = '0' + arr[i];
        num[1] = ' ';
        num[2] = '\0';
        mini_printf(num);
    }
    mini_printf("\n");
    
    /* Réallouer pour 10 éléments */
    arr = (int*)mini_realloc(arr, sizeof(int) * 10);
    if (arr == NULL) {
        mini_printf("Échec realloc\n");
        return;
    }
    
    /* Vérifier que les données sont préservées */
    mini_printf("Après realloc: ");
    for (int i = 0; i < 5; i++) {
        char num[10];
        num[0] = '0' + arr[i];
        num[1] = ' ';
        num[2] = '\0';
        mini_printf(num);
    }
    mini_printf("\n");
    
    /* Ajouter de nouvelles valeurs */
    for (int i = 5; i < 10; i++) {
        arr[i] = i + 1;
    }
    
    mini_free(arr);
    mini_printf("Realloc test réussi\n\n");
}

void test_sort() {
    mini_printf("=== Test mini_sort ===\n");
    
    /* Créer un fichier non trié */
    MYFILE* f = mini_fopen("test_sort.txt", 'w');
    if (f != NULL) {
        char* content = "zebra\napple\nbanana\ncherry\napricot\n";
        mini_fwrite(content, 1, mini_strlen(content), f);
        mini_fclose(f);
    }
    
    mini_printf("Avant tri:\n");
    mini_cat("test_sort.txt");
    
    /* Trier le fichier */
    int lines = mini_sort("test_sort.txt");
    
    mini_printf("\nAprès tri (");
    char count_str[20];
    count_str[0] = '0' + lines;
    count_str[1] = '\0';
    mini_printf(count_str);
    mini_printf(" lignes):\n");
    
    mini_cat("test_sort.txt");
    mini_printf("\n");
}

void test_alignment() {
    mini_printf("=== Test Alignement Simple ===\n");
    
    /* Allouer différentes tailles */
    void* p1 = mini_calloc(1, 1);    // Demande 1, devrait allouer 8
    void* p2 = mini_calloc(1, 5);    // Demande 5, devrait allouer 8
    void* p3 = mini_calloc(1, 9);    // Demande 9, devrait allouer 16
    void* p4 = mini_calloc(1, 15);   // Demande 15, devrait allouer 16
    void* p5 = mini_calloc(1, 16);   // Demande 16, devrait allouer 16
    void* p6 = mini_calloc(1, 17);   // Demande 17, devrait allouer 24
    
    /* Vérifier l'alignement */
    int all_aligned = 1;
    
    if (((unsigned long)p1) % 8 != 0) { 
        mini_printf("✗ p1 non aligné\n"); 
        all_aligned = 0; 
    }
    if (((unsigned long)p2) % 8 != 0) { 
        mini_printf("✗ p2 non aligné\n"); 
        all_aligned = 0; 
    }
    if (((unsigned long)p3) % 8 != 0) { 
        mini_printf("✗ p3 non aligné\n"); 
        all_aligned = 0; 
    }
    if (((unsigned long)p4) % 8 != 0) { 
        mini_printf("✗ p4 non aligné\n"); 
        all_aligned = 0; 
    }
    if (((unsigned long)p5) % 8 != 0) { 
        mini_printf("✗ p5 non aligné\n"); 
        all_aligned = 0; 
    }
    if (((unsigned long)p6) % 8 != 0) { 
        mini_printf("✗ p6 non aligné\n"); 
        all_aligned = 0; 
    }
    
    if (all_aligned) {
        mini_printf("✓ Tous les blocs sont alignés sur 8 octets\n");
    }
    
    /* Vérifier les tailles allouées */
    extern malloc_element *malloc_list;
    malloc_element *current = malloc_list;
    
    mini_printf("\nTailles réellement allouées :\n");
    while (current != NULL) {
        if (current->f == p1) {
            char size_str[20];
            int_to_string(current->size, size_str);
            mini_printf("  p1 (demandé 1)  : ");
            mini_printf(size_str);
            mini_printf(" octets ");
            if (current->size == 8) mini_printf("✓\n"); else mini_printf("✗\n");
        }
        if (current->f == p2) {
            char size_str[20];
            int_to_string(current->size, size_str);
            mini_printf("  p2 (demandé 5)  : ");
            mini_printf(size_str);
            mini_printf(" octets ");
            if (current->size == 8) mini_printf("✓\n"); else mini_printf("✗\n");
        }
        if (current->f == p3) {
            char size_str[20];
            int_to_string(current->size, size_str);
            mini_printf("  p3 (demandé 9)  : ");
            mini_printf(size_str);
            mini_printf(" octets ");
            if (current->size == 16) mini_printf("✓\n"); else mini_printf("✗\n");
        }
        if (current->f == p4) {
            char size_str[20];
            int_to_string(current->size, size_str);
            mini_printf("  p4 (demandé 15) : ");
            mini_printf(size_str);
            mini_printf(" octets ");
            if (current->size == 16) mini_printf("✓\n"); else mini_printf("✗\n");
        }
        if (current->f == p5) {
            char size_str[20];
            int_to_string(current->size, size_str);
            mini_printf("  p5 (demandé 16) : ");
            mini_printf(size_str);
            mini_printf(" octets ");
            if (current->size == 16) mini_printf("✓\n"); else mini_printf("✗\n");
        }
        if (current->f == p6) {
            char size_str[20];
            int_to_string(current->size, size_str);
            mini_printf("  p6 (demandé 17) : ");
            mini_printf(size_str);
            mini_printf(" octets ");
            if (current->size == 24) mini_printf("✓\n"); else mini_printf("✗\n");
        }
        current = current->next;
    }
    
    mini_free(p1);
    mini_free(p2);
    mini_free(p3);
    mini_free(p4);
    mini_free(p5);
    mini_free(p6);
    
    mini_printf("\n");
}

int main(){
    test_calloc();
    test_free();
    test_printf();
    //test_scanf();
    test_strlen();
    test_strcmp();
    test_strcpy();
    test_perror();
    test_io();
    test_fgetc_fputc();
    test_touch();
    test_cp();
    test_echo();
    test_cat();
    test_head();
    test_tail();
    test_grep();
    test_wc();
    //test_clean();
    test_ls();
    test_chmod();
    test_ln();
    test_quickdiff();
    test_mkdir_rmdir();
    test_mv();
    test_rm();
    test_getenv_setenv();
    test_alignment();
    test_realloc();
    test_sort();
    test_exit_flush();
    mini_exit(0);
}