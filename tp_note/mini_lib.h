#ifndef MINI_LIB_H
#define MINI_LIB_H

typedef struct malloc_element{
    void*f;
    int size;
    int status;
    struct malloc_element* next;
}malloc_element;

typedef struct MYFILE {
    int fd;
    void * buffer_read;
    void * buffer_write;
    int ind_read;
    int ind_write ;
}MYFILE;

typedef struct file_list {
    MYFILE* file;
    struct file_list* next;
} file_list_element;

/* ===== VARIABLES GLOBALES ===== */
extern malloc_element *malloc_list;
extern char *buffer;
extern int ind;
extern file_list_element* open_files_list;

/* ===== GESTION MÉMOIRE ===== */
extern void* mini_calloc (int size_element, int number_element);
extern void mini_free(void* ptr);
extern void mini_exit(int status);
extern void* mini_realloc(void* ptr, int new_size);

/* ===== GESTION CHAÎNES ===== */
extern void mini_printf(char* msg);
extern int mini_scanf(char* buffer, int size_buffer);
extern int mini_strlen(char* s);
extern int mini_strcpy(char* s, char *d);
extern int mini_strcmp(char* s1, char* s2);
extern void mini_perror(char* message);
extern char* mini_getenv(char* var);
extern int mini_setenv(char* var_value);

/* ===== GESTION I/O ===== */
extern MYFILE* mini_fopen(char* file, char mode);
extern int mini_fread(void* buffer,int size_element, int number_element, MYFILE* file);
extern int mini_fwrite(void* buffer, int size_element, int number_element, MYFILE* file);
extern int mini_fclose(MYFILE* file);
extern int mini_fflush(MYFILE* file);
extern int mini_fgetc(MYFILE* file);
extern int mini_fputc(MYFILE* file, char c);

/* ===== COMMANDES SYSTÈME SIMPLES ===== */
extern int mini_touch(char* filename);
extern int mini_cp(char* source, char* dest);
extern int mini_echo(char* chaine);
extern int mini_cat(char* filename);
extern int mini_head(char* filename, int lines);
extern int mini_tail(char* filename, int lines);
extern int mini_clean(char* filename);
extern int mini_grep(char* search_string, char* filename);  
extern int mini_wc(char* filename);
extern void int_to_string(int num, char* str); 
extern int mini_atoi(char*s);
/* ===== COMMANDES SYSTÈME AVANCÉES ===== */
extern int mini_ls(char* dirname);
extern int mini_chmod(char* permissions, char* filename);     
extern int mini_ln(char* source, char* dest);                 
extern int mini_quickdiff(char* file1, char* file2);          
extern int mini_mkdir(char* dirname);                         
extern int mini_mv(char* source, char* dest);                 
extern int mini_rm(char* filename);                           
extern int mini_rmdir(char* dirname);                         
extern int mini_sort(char* filename); 

/* ===== SHELL ===== */
extern void mini_shell(void);

#endif /*MINI_LIB_H*/