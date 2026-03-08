#include <sys/stat.h>
#include <unistd.h>
#include <sys/types.h>
#include <dirent.h>
#include "mini_lib.h"



int mini_touch(char* filename) {
    if (filename == NULL) {
        mini_printf("mini_touch: missing filename\n");
        return -1;
    }
    
    MYFILE* f = mini_fopen(filename, 'w');
    if (f == NULL) {
        mini_perror("mini_touch");
        return -1;
    }
    
    mini_fclose(f);
    return 0;
}

int mini_cp(char* source, char* dest) {
    if (source == NULL || dest == NULL) {
        mini_printf("mini_cp: missing arguments\n");
        return -1;
    }
    
    MYFILE* src = mini_fopen(source, 'r');
    if (src == NULL) {
        mini_perror("mini_cp: source");
        return -1;
    }
    
    MYFILE* dst = mini_fopen(dest, 'w');
    if (dst == NULL) {
        mini_perror("mini_cp: dest");
        mini_fclose(src);
        return -1;
    }
    
    char buffer[1024];
    int n;
    int total = 0;
    
    while ((n = mini_fread(buffer, 1, 1024, src)) > 0) {
        if (mini_fwrite(buffer, 1, n, dst) != n) {
            mini_perror("mini_cp: write error");
            mini_fclose(src);
            mini_fclose(dst);
            return -1;
        }
        total += n;
    }
    
    mini_fclose(src);
    mini_fclose(dst);
    
    return total;
}

int mini_echo(char* chaine) {
    if (chaine == NULL) {
        mini_printf("\n");
        return 0;
    }
    
    mini_printf(chaine);
    mini_printf("\n");
    
    return 0;
}

int mini_cat(char* filename) {
    if (filename == NULL) {
        mini_printf("mini_cat: missing filename\n");
        return -1;
    }
    
    MYFILE* f = mini_fopen(filename, 'r');
    if (f == NULL) {
        mini_perror("mini_cat");
        return -1;
    }
    
    int c;
    while ((c = mini_fgetc(f)) != -1) {
        char str[2];
        str[0] = (char)c;
        str[1] = '\0';
        mini_printf(str);
    }
    
    mini_fclose(f);
    return 0;
}

int mini_head(char* filename, int lines) {
    if (filename == NULL) {
        mini_printf("mini_head: missing filename\n");
        return -1;
    }
    
    if (lines <= 0) {
        mini_printf("mini_head: invalid number of lines\n");
        return -1;
    }
    
    MYFILE* f = mini_fopen(filename, 'r');
    if (f == NULL) {
        mini_perror("mini_head");
        return -1;
    }
    
    int line_count = 0;
    int c;
    
    while ((c = mini_fgetc(f)) != -1 && line_count < lines) {
        char ch = (char)c;
        char str[2];
        str[0] = ch;
        str[1] = '\0';
        mini_printf(str);
        
        if (ch == '\n') {
            line_count++;
        }
    }
    
    mini_fclose(f);
    return line_count;
}

int mini_tail(char* filename, int lines) {
    if (filename == NULL) {
        mini_printf("mini_tail: missing filename\n");
        return -1;
    }
    
    if (lines <= 0) {
        mini_printf("mini_tail: invalid number of lines\n");
        return -1;
    }
    
    MYFILE* f = mini_fopen(filename, 'r');
    if (f == NULL) {
        mini_perror("mini_tail");
        return -1;
    }
    
    char** line_buffer = (char**)mini_calloc(sizeof(char*), lines);
    int line_index = 0;
    int total_lines = 0;
    int c;
    
    for (int i = 0; i < lines; i++) {
        line_buffer[i] = (char*)mini_calloc(sizeof(char), 2048);
    }
    
    char current_line[2048];
    int pos = 0;
    
    while ((c = mini_fgetc(f)) != -1) {
        if (c == '\n') {
            current_line[pos] = '\0';
            mini_strcpy(current_line, line_buffer[line_index]);
            line_index = (line_index + 1) % lines;
            total_lines++;
            pos = 0;
        } else if (pos < 2047) {
            current_line[pos++] = (char)c;
        }
    }
    
    if (pos > 0) {
        current_line[pos] = '\0';
        mini_strcpy(current_line, line_buffer[line_index]);
        total_lines++;
    }
    
    mini_fclose(f);
    
    int lines_to_display = (total_lines < lines) ? total_lines : lines;
    int start_index;
    
    if (total_lines <= lines) {
        start_index = 0;
    } else {
        start_index = line_index;
    }
    
    for (int i = 0; i < lines_to_display; i++) {
        int idx = (start_index + i) % lines;
        if (line_buffer[idx][0] != '\0') {
            mini_printf(line_buffer[idx]);
            mini_printf("\n");
        }
    }
    
    for (int i = 0; i < lines; i++) {
        mini_free(line_buffer[i]);
    }
    mini_free(line_buffer);
    
    return lines_to_display;
}

int mini_clean(char* filename) {
    if (filename == NULL) {
        mini_printf("mini_clean: missing filename\n");
        return -1;
    }
    
    MYFILE* f = mini_fopen(filename, 'w');
    if (f == NULL) {
        mini_perror("mini_clean");
        return -1;
    }
    
    mini_fclose(f);
    return 0;
}

/* Fonction auxiliaire  pour mini_grep */
static int contains_string(char* line, char* search_string) {
    int line_len = mini_strlen(line);
    int search_len = mini_strlen(search_string);
    
    if (search_len > line_len) return 0;
    if (search_len == 0) return 0;
    
    for (int i = 0; i <= line_len - search_len; i++) {
        int match = 1;
        for (int j = 0; j < search_len; j++) {
            if (line[i + j] != search_string[j]) {
                match = 0;
                break;
            }
        }
        if (match) return 1;
    }
    return 0;
}

int mini_grep(char* search_string, char* filename) {
    if (filename == NULL || search_string == NULL) {
        mini_printf("mini_grep: missing arguments\n");
        return -1;
    }
    
    MYFILE* f = mini_fopen(filename, 'r');
    if (f == NULL) {
        mini_perror("mini_grep");
        return -1;
    }
    
    char line[2048];
    int line_index = 0;
    int c;
    int found = 0;
    
    while ((c = mini_fgetc(f)) != -1) {
        if (c == '\n') {
            line[line_index] = '\0';
            
            if (contains_string(line, search_string)) {
                mini_printf(line);
                mini_printf("\n");
                found++;
            }
            
            line_index = 0;
        } else {
            if (line_index < 2047) {
                line[line_index++] = (char)c;
            }
        }
    }
    
    if (line_index > 0) {
        line[line_index] = '\0';
        if (contains_string(line, search_string)) {
            mini_printf(line);
            mini_printf("\n");
            found++;
        }
    }
    
    mini_fclose(f);
    return found;
}



/* Fonction auxiliaire : vérifie si un caractère est un séparateur */
static int is_word_separator(int c) {
    // Seuls les espaces, tabulations et sauts de ligne comptent pour wc
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
}

int mini_wc(char* filename) {
    if (filename == NULL) return -1;
    
    MYFILE* f = mini_fopen(filename, 'r');
    if (f == NULL) {
        mini_perror("mini_wc");
        return -1;
    }
    
    int word_count = 0;
    int in_word = 0; 
    int c;
    
    // Lecture caractère par caractère via le buffer IO
    while ((c = mini_fgetc(f)) != -1) {
        if (is_word_separator(c)) {
            in_word = 0; // On est sur un espace : on n'est plus dans un mot
        } else if (c != '\0') { // On ignore le \0 s'il est présent en fin de fichier
            if (in_word == 0) {
                word_count++; // Premier caractère d'un mot détecté
                in_word = 1;
            }
        }
    }
    
    mini_fclose(f);
    
    // Affichage 
    char count_str[20];
    int_to_string(word_count, count_str);
    mini_printf(count_str);
    mini_printf(" ");
    mini_printf(filename);
    mini_printf("\n");
    
    return word_count;
}

/* Fonction auxiliaire : concatène deux chaînes */
static int mini_strcat(char* dest, char* src) {
    int dest_len = mini_strlen(dest);
    int i = 0;
    
    while (src[i] != '\0') {
        dest[dest_len + i] = src[i];
        i++;
    }
    dest[dest_len + i] = '\0';
    
    return dest_len + i;
}

/* Fonction auxiliaire : convertit un long en chaîne */
static void format_long(long num, char* str) {
    int i = 0;
    
    if (num == 0) {
        str[0] = '0';
        str[1] = '\0';
        return;
    }
    
    long temp = num;
    int digits = 0;
    while (temp > 0) {
        temp /= 10;
        digits++;
    }
    
    i = digits;
    str[i] = '\0';
    while (num > 0) {
        str[--i] = (num % 10) + '0';
        num /= 10;
    }
}

/* Affiche les détails d'un fichier */
static void display_file_details(char* filename, char* dirname) {
    struct stat st;
    char fullpath[512];

    mini_strcpy(dirname, fullpath);
    if (mini_strcmp(dirname, ".") != 0 && mini_strcmp(dirname, "") != 0) {
        mini_strcat(fullpath, "/");
    } else {
        fullpath[0] = '\0';
    }
    mini_strcat(fullpath, filename);

    if (stat(fullpath, &st) == -1) {
        mini_perror("stat");
        return;
    }

    if (S_ISDIR(st.st_mode)) mini_printf("d");
    else if (S_ISLNK(st.st_mode)) mini_printf("l");
    else if (S_ISREG(st.st_mode)) mini_printf("-");
    else mini_printf("?");

    mini_printf((st.st_mode & S_IRUSR) ? "r" : "-");
    mini_printf((st.st_mode & S_IWUSR) ? "w" : "-");
    mini_printf((st.st_mode & S_IXUSR) ? "x" : "-");
    
    mini_printf((st.st_mode & S_IRGRP) ? "r" : "-");
    mini_printf((st.st_mode & S_IWGRP) ? "w" : "-");
    mini_printf((st.st_mode & S_IXGRP) ? "x" : "-");
    
    mini_printf((st.st_mode & S_IROTH) ? "r" : "-");
    mini_printf((st.st_mode & S_IWOTH) ? "w" : "-");
    mini_printf((st.st_mode & S_IXOTH) ? "x" : "-");

    mini_printf(" ");

    char nlink_str[20];
    format_long(st.st_nlink, nlink_str);
    mini_printf(nlink_str);
    mini_printf(" ");

    char uid_str[20];
    format_long(st.st_uid, uid_str);
    mini_printf(uid_str);
    mini_printf(" ");

    char gid_str[20];
    format_long(st.st_gid, gid_str);
    mini_printf(gid_str);
    mini_printf(" ");

    char size_str[20];
    format_long(st.st_size, size_str);
    mini_printf(size_str);
    mini_printf(" ");

    mini_printf(filename);
    mini_printf("\n");
}

int mini_ls(char* dirname) {
    DIR* dirstream;
    struct dirent* entry;
    int count = 0;
    
    if (dirname == NULL) {
        dirname = ".";
    }
    
    dirstream = opendir(dirname);
    if (dirstream == NULL) {
        mini_perror("mini_ls");
        return -1;
    }
    
    while ((entry = readdir(dirstream)) != NULL) {
        if (mini_strcmp(entry->d_name, ".") == 0 || 
            mini_strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        display_file_details(entry->d_name, dirname);
        count++;
    }
    
    closedir(dirstream);
    return count;
}



/* mini_chmod : change les permissions d'un fichier */
int mini_chmod(char* permissions, char* filename) {
    if (permissions == NULL || filename == NULL) {
        mini_printf("mini_chmod: missing arguments\n");
        return -1;
    }
    
    /* Convertir les permissions en octal (ex: "777" -> 0777) */
    int mode = 0;
    int i = 0;
    
    while (permissions[i] != '\0' && i < 3) {
        if (permissions[i] < '0' || permissions[i] > '7') {
            mini_printf("mini_chmod: invalid permissions\n");
            return -1;
        }
        mode = mode * 8 + (permissions[i] - '0');
        i++;
    }
    
    /* Appliquer les permissions avec chmod */
    if (chmod(filename, mode) == -1) {
        mini_perror("mini_chmod");
        return -1;
    }
    
    return 0;
}

/* mini_ln : crée un lien symbolique */
int mini_ln(char* source, char* dest) {
    if (source == NULL || dest == NULL) {
        mini_printf("mini_ln: missing arguments\n");
        return -1;
    }
    
    if (symlink(source, dest) == -1) {
        mini_perror("mini_ln");
        return -1;
    }
    
    return 0;
}

/* mini_quickdiff : affiche les lignes différentes entre deux fichiers */
int mini_quickdiff(char* file1, char* file2) {
    if (file1 == NULL || file2 == NULL) {
        mini_printf("mini_quickdiff: missing arguments\n");
        return -1;
    }
    
    MYFILE* f1 = mini_fopen(file1, 'r');
    if (f1 == NULL) {
        mini_perror("mini_quickdiff: file1");
        return -1;
    }
    
    MYFILE* f2 = mini_fopen(file2, 'r');
    if (f2 == NULL) {
        mini_perror("mini_quickdiff: file2");
        mini_fclose(f1);
        return -1;
    }
    
    char line1[2048];
    char line2[2048];
    int line_num = 1;
    int diff_count = 0;
    int c1, c2;
    int pos1 = 0, pos2 = 0;
    
    while (1) {
        /* Lire une ligne du fichier 1 */
        pos1 = 0;
        while ((c1 = mini_fgetc(f1)) != -1 && c1 != '\n' && pos1 < 2047) {
            line1[pos1++] = (char)c1;
        }
        line1[pos1] = '\0';
        
        /* Lire une ligne du fichier 2 */
        pos2 = 0;
        while ((c2 = mini_fgetc(f2)) != -1 && c2 != '\n' && pos2 < 2047) {
            line2[pos2++] = (char)c2;
        }
        line2[pos2] = '\0';
        
        /* Si les deux fichiers sont terminés */
        if (c1 == -1 && c2 == -1) {
            break;
        }
        
        /* Si un seul fichier est terminé ou si les lignes diffèrent */
        if (c1 == -1 || c2 == -1 || mini_strcmp(line1, line2) != 0) {
            char num_str[20];
            int_to_string(line_num, num_str);
            
            mini_printf("Line ");
            mini_printf(num_str);
            mini_printf(":\n");
            
            if (c1 != -1) {
                mini_printf("< ");
                mini_printf(line1);
                mini_printf("\n");
            }
            
            if (c2 != -1) {
                mini_printf("> ");
                mini_printf(line2);
                mini_printf("\n");
            }
            
            diff_count++;
        }
        
        /* Si un fichier est terminé, continuer à lire l'autre */
        if (c1 == -1 && c2 != -1) {
            while (c2 != -1) {
                line_num++;
                pos2 = 0;
                while ((c2 = mini_fgetc(f2)) != -1 && c2 != '\n' && pos2 < 2047) {
                    line2[pos2++] = (char)c2;
                }
                if (pos2 > 0) {
                    line2[pos2] = '\0';
                    char num_str[20];
                    int_to_string(line_num, num_str);
                    mini_printf("Line ");
                    mini_printf(num_str);
                    mini_printf(":\n> ");
                    mini_printf(line2);
                    mini_printf("\n");
                    diff_count++;
                }
            }
            break;
        }
        
        if (c2 == -1 && c1 != -1) {
            while (c1 != -1) {
                line_num++;
                pos1 = 0;
                while ((c1 = mini_fgetc(f1)) != -1 && c1 != '\n' && pos1 < 2047) {
                    line1[pos1++] = (char)c1;
                }
                if (pos1 > 0) {
                    line1[pos1] = '\0';
                    char num_str[20];
                    int_to_string(line_num, num_str);
                    mini_printf("Line ");
                    mini_printf(num_str);
                    mini_printf(":\n< ");
                    mini_printf(line1);
                    mini_printf("\n");
                    diff_count++;
                }
            }
            break;
        }
        
        line_num++;
    }
    
    mini_fclose(f1);
    mini_fclose(f2);
    
    return diff_count;
}

/* mini_mkdir : crée un répertoire */
int mini_mkdir(char* dirname) {
    if (dirname == NULL) {
        mini_printf("mini_mkdir: missing directory name\n");
        return -1;
    }
    
    if (mkdir(dirname, 0755) == -1) {
        mini_perror("mini_mkdir");
        return -1;
    }
    
    return 0;
}

/* mini_mv : déplace/renomme un fichier */
int mini_mv(char* source, char* dest) {
    if (source == NULL || dest == NULL) {
        mini_printf("mini_mv: missing arguments\n");
        return -1;
    }
    
    /* Alternative pure appels système : */
    if (link(source, dest) == -1) {
        mini_perror("mini_mv: link");
        return -1;
    }
    
    if (unlink(source) == -1) {
        mini_perror("mini_mv: unlink");
        unlink(dest);  // Annuler le link
        return -1;
    }
    
    return 0;
}

/* mini_rm : supprime un fichier régulier */
int mini_rm(char* filename) {
    struct stat st;
    
    if (filename == NULL) {
        mini_printf("mini_rm: missing filename\n");
        return -1;
    }
    
    /* Vérifier que c'est un fichier régulier */
    if (stat(filename, &st) == -1) {
        mini_perror("mini_rm: stat");
        return -1;
    }
    
    if (!S_ISREG(st.st_mode)) {
        mini_printf("mini_rm: not a regular file\n");
        return -1;
    }
    
    if (unlink(filename) == -1) {
        mini_perror("mini_rm");
        return -1;
    }
    
    return 0;
}

/* mini_rmdir : supprime un répertoire vide */
int mini_rmdir(char* dirname) {
    struct stat st;
    
    if (dirname == NULL) {
        mini_printf("mini_rmdir: missing directory name\n");
        return -1;
    }
    
    /* Vérifier que c'est un répertoire */
    if (stat(dirname, &st) == -1) {
        mini_perror("mini_rmdir: stat");
        return -1;
    }
    
    if (!S_ISDIR(st.st_mode)) {
        mini_printf("mini_rmdir: not a directory\n");
        return -1;
    }
    
    if (rmdir(dirname) == -1) {
        mini_perror("mini_rmdir");
        return -1;
    }
    
    return 0;
}

/* Fonction auxiliaire : compare deux chaînes pour le tri */
static int compare_lines(char* line1, char* line2) {
    return mini_strcmp(line1, line2);
}

/* Fonction auxiliaire : tri à bulles des lignes */
static void bubble_sort_lines(char** lines, int count) {
    int i, j;
    char* temp;
    
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (compare_lines(lines[j], lines[j + 1]) > 0) {
                /* Échanger lines[j] et lines[j+1] */
                temp = lines[j];
                lines[j] = lines[j + 1];
                lines[j + 1] = temp;
            }
        }
    }
}

int mini_sort(char* filename) {
    if (filename == NULL) {
        mini_printf("mini_sort: missing filename\n");
        return -1;
    }
    
    MYFILE* f = mini_fopen(filename, 'r');
    if (f == NULL) {
        mini_perror("mini_sort");
        return -1;
    }
    
    /* Lire toutes les lignes */
    char** lines = (char**)mini_calloc(sizeof(char*), 1024);  /* Max 1024 lignes */
    int line_count = 0;
    int c;
    char current_line[2048];
    int pos = 0;
    
    while ((c = mini_fgetc(f)) != -1) {
        if (c == '\n') {
            current_line[pos] = '\0';
            
            /* Allouer et copier la ligne */
            int len = mini_strlen(current_line);
            lines[line_count] = (char*)mini_calloc(sizeof(char), len + 1);
            mini_strcpy(current_line, lines[line_count]);
            
            line_count++;
            pos = 0;
            
            if (line_count >= 1024) {
                mini_printf("mini_sort: too many lines (max 1024)\n");
                break;
            }
        } else if (pos < 2047) {
            current_line[pos++] = (char)c;
        }
    }
    
    /* Traiter la dernière ligne si elle n'a pas de \n final */
    if (pos > 0) {
        current_line[pos] = '\0';
        int len = mini_strlen(current_line);
        lines[line_count] = (char*)mini_calloc(sizeof(char), len + 1);
        mini_strcpy(current_line, lines[line_count]);
        line_count++;
    }
    
    mini_fclose(f);
    
    /* Trier les lignes */
    bubble_sort_lines(lines, line_count);
    
    /* Réécrire le fichier trié */
    f = mini_fopen(filename, 'w');
    if (f == NULL) {
        mini_perror("mini_sort");
        
        /* Libérer la mémoire */
        for (int i = 0; i < line_count; i++) {
            mini_free(lines[i]);
        }
        mini_free(lines);
        
        return -1;
    }
    
    /* Écrire chaque ligne triée */
    for (int i = 0; i < line_count; i++) {
        mini_fwrite(lines[i], 1, mini_strlen(lines[i]), f);
        mini_fwrite("\n", 1, 1, f);
    }
    
    mini_fclose(f);
    
    /* Libérer la mémoire */
    for (int i = 0; i < line_count; i++) {
        mini_free(lines[i]);
    }
    mini_free(lines);
    
    return line_count;
}