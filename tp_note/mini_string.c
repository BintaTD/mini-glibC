#define _DEFAULT_SOURCE
#include <unistd.h>
#include "mini_lib.h"
#include <errno.h>

#define BUF_SIZE 1024

/* Tampon global */
char *buffer = NULL;

/* Index de la première case vide du tampon (-1 = non instancié) */
int ind = -1;



void mini_printf(char *msg){
    
    int i;
    /*initialisation du buffer */
    if (ind == -1) {
        buffer = (char*)mini_calloc(sizeof(char), BUF_SIZE);
        if (buffer == NULL) {
            return;
        }
        ind = 0;  /* Buffer instancié et vide */
    }
    
    /* Si msg est NULL, on ne fait rien*/
    if (msg == NULL) {
        return;
    }
    
    /*Sinon, parcourir la chaîne msg */
    i = 0;
    while (msg[i] != '\0') {
        /* Ajouter le caractère au buffer */
        buffer[ind] = msg[i];
        ind++;
        
        /* Si le buffer est plein ou si on rencontre '\n', vider le buffer */
        if (ind >= BUF_SIZE || msg[i] == '\n') {
            /* Afficher le contenu du buffer */
            write(1, buffer, ind);
            
            /* Réinitialiser l'index */
            ind = 0;
        }
        
        i++;
    }
}

int mini_scanf(char *buffer, int size_buffer){
    int nb_read;
    int i;
    
    /* Vérification des paramètres */
    if (buffer == NULL || size_buffer <= 0) {
        return -1;
    }
    
    /* Lire depuis stdin (fd = 0) */
    /* On lit au maximum size_buffer-1 pour le '\0' */
    nb_read = read(0, buffer, size_buffer - 1);
    
    /* Erreur de lecture */
    if (nb_read < 0) {
        return -1;
    }
    
    /* Chercher '\n' et le remplacer par '\0' */
    for (i = 0; i < nb_read; i++) {
        if (buffer[i] == '\n') {
            buffer[i] = '\0';
            return i;  /* Retourne le nombre avant '\n' */
        }
    }
    
    /* Ajouter '\0' terminal */
    buffer[nb_read] = '\0';
    
    return nb_read;
}

int mini_strlen(char *s){
    int length = 0;
    
    if (s == NULL) {
        return 0;
    }
    
    while (s[length] != '\0') {
        length++;
    }
    
    return length;
}

int mini_strcpy(char *s, char *d){

    int i;    
    /* Vérification des paramètres */
    if (s == NULL || d == NULL) {
        return -1;
    }
    
    /* Copier caractère par caractère jusqu'au '\0' */
    i = 0;
    while (s[i] != '\0') {
        d[i] = s[i];
        i++;
    }
    
    /* Copier le '\0' terminal */
    d[i] = '\0';
    
    /* Retourner le nombre de caractères copiés (sans le '\0') */
    return i;
}

int mini_strcmp(char *s1, char *s2)
{
    int i;
    
    /* Vérification des paramètres */
    if (s1 == NULL && s2 == NULL) {
        return 0;  /* Les deux sont NULL, considérées égales */
    }
    if (s1 == NULL) {
        return -1;  /* s1 NULL, s2 non-NULL */
    }
    if (s2 == NULL) {
        return 1;   /* s1 non-NULL, s2 NULL */
    }
    
    /* Comparer caractère par caractère */
    i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) {
            /* Différence trouvée */
            return s1[i] - s2[i];
        }
        i++;
    }
    
    /* Si on arrive ici, soit les chaînes sont identiques,
       soit l'une est plus longue que l'autre */
    return s1[i] - s2[i];
}

void mini_perror(char *message){
    extern int errno;
    char num_str[20];
    int tmp_errno = errno;
    int i;
    
    /* 1. Afficher le message utilisateur sur stderr (descripteur 2) */
    if (message != NULL) {
        write(2, message, mini_strlen(message));
        write(2, ": ", 2);
    }
    
    /* 2. Afficher "errno=" sur stderr */
    write(2, "errno=", 6);
    
    /* 3. Conversion de errno en chaîne (Ta logique est bonne) */
    i = 0;
    if (tmp_errno == 0) {
        num_str[i++] = '0';
    } else {
        int tmp = tmp_errno;
        int digits[20];
        int num_digits = 0;
        while (tmp > 0 && num_digits < 20) {
            digits[num_digits++] = tmp % 10;
            tmp /= 10;
        }
        while (num_digits > 0) {
            num_str[i++] = '0' + digits[--num_digits];
        }
    }
    num_str[i] = '\0';
    
    /* 4. Écrire le numéro et le saut de ligne sur stderr */
    write(2, num_str, i);
    write(2, "\n", 1);
}

/* Fonction pour rechercher une variable d'environnement */
char* mini_getenv(char* var) {
    extern char** environ;
    int var_len;
    int i;
    
    if (var == NULL) {
        return NULL;
    }
    
    var_len = mini_strlen(var);
    i = 0;
    
    while (environ[i] != NULL) {
        int j = 0;
        
        /* Comparer le nom de la variable */
        while (j < var_len && environ[i][j] == var[j]) {
            j++;
        }
        
        /* Si on a trouvé la variable suivie de '=' */
        if (j == var_len && environ[i][j] == '=') {
            return &environ[i][j + 1];  /* Retourner la valeur */
        }
        
        i++;
    }
    
    return NULL;  /* Variable non trouvée */
}


/* Fonction pour définir une variable d'environnement */
int mini_setenv(char* var_value) {
    extern char** environ;
    int var_len = 0;
    int i = 0;
    int env_count = 0;
    char** new_environ;
    
    if (var_value == NULL) {
        return -1;
    }
    
    /* Trouver la longueur du nom de variable (avant '=') */
    while (var_value[var_len] != '\0' && var_value[var_len] != '=') {
        var_len++;
    }
    
    if (var_value[var_len] != '=') {
        return -1;  /* Format invalide */
    }
    
    /* Compter le nombre de variables existantes */
    while (environ[env_count] != NULL) {
        env_count++;
    }
    
    /* Chercher si la variable existe déjà */
    for (i = 0; i < env_count; i++) {
        int j = 0;
        
        /* Comparer le nom de la variable */
        while (j < var_len && environ[i][j] == var_value[j]) {
            j++;
        }
        
        if (j == var_len && environ[i][j] == '=') {
            /* Variable trouvée, la remplacer */
            /* Allouer de la mémoire pour stocker la nouvelle valeur */
            int new_len = mini_strlen(var_value);
            char* new_value = (char*)mini_calloc(sizeof(char), new_len + 1);
            if (new_value == NULL) {
                return -1;
            }
            mini_strcpy(var_value, new_value);
            environ[i] = new_value;
            return 0;
        }
    }
    
    /* Variable non trouvée, il faut l'ajouter */
    /* Allouer un nouveau tableau environ avec une entrée de plus */
    new_environ = (char**)mini_calloc(sizeof(char*), env_count + 2);
    if (new_environ == NULL) {
        return -1;
    }
    
    /* Copier toutes les variables existantes */
    for (i = 0; i < env_count; i++) {
        new_environ[i] = environ[i];
    }
    
    /* Allouer et copier la nouvelle variable */
    int new_len = mini_strlen(var_value);
    char* new_value = (char*)mini_calloc(sizeof(char), new_len + 1);
    if (new_value == NULL) {
        mini_free(new_environ);
        return -1;
    }
    mini_strcpy(var_value, new_value);
    
    /* Ajouter la nouvelle variable */
    new_environ[env_count] = new_value;
    new_environ[env_count + 1] = NULL;
    
    /* Remplacer l'ancien environ par le nouveau */
    environ = new_environ;
    
    return 0;
}

void int_to_string(int num, char* str) {
    int i = 0;
    int temp = num;
    
    if (num == 0) {
        str[0] = '0';
        str[1] = '\0';
        return;
    }
    
    int is_negative = 0;
    if (num < 0) {
        is_negative = 1;
        num = -num;
        temp = num;
    }
    
    int digits = 0;
    while (temp > 0) {
        temp /= 10;
        digits++;
    }
    
    i = digits;
    if (is_negative) {
        i++;
    }
    str[i] = '\0';
    
    while (num > 0) {
        str[--i] = (num % 10) + '0';
        num /= 10;
    }
    
    if (is_negative) {
        str[0] = '-';
    }
}

int mini_atoi(char* s) {
    int res = 0;
    while (*s >= '0' && *s <= '9') {
        res = res * 10 + (*s - '0');
        s++;
    }
    return res;
}