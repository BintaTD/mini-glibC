#include "mini_lib.h"
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#define MAX_ARGS 64
#define MAX_LINE 2048
#define MAX_ENV 100

/* Variables globales pour l'environnement */
extern char** environ;

/* Fonction auxiliaire : trim les espaces en début et fin */
static void trim(char* str) {
    int start = 0;
    int end = mini_strlen(str) - 1;
    
    /* Supprimer les espaces au début */
    while (str[start] == ' ' || str[start] == '\t') {
        start++;
    }
    
    /* Supprimer les espaces à la fin */
    while (end >= start && (str[end] == ' ' || str[end] == '\t' || str[end] == '\n')) {
        end--;
    }
    
    /* Décaler la chaîne */
    int i;
    for (i = 0; i <= end - start; i++) {
        str[i] = str[start + i];
    }
    str[i] = '\0';
}

/* Fonction auxiliaire : split une chaîne par un délimiteur */
static int split_string(char* str, char** args, char delimiter) {
    int count = 0;
    int i = 0;
    int start = 0;
    int in_quotes = 0;
    
    while (str[i] != '\0' && count < MAX_ARGS - 1) {
        /* Gestion des guillemets */
        if (str[i] == '"') {
            in_quotes = !in_quotes;
            i++;
            continue;
        }
        
        /* Si on trouve le délimiteur et qu'on n'est pas dans des guillemets */
        if (str[i] == delimiter && !in_quotes) {
            str[i] = '\0';
            args[count] = &str[start];
            trim(args[count]);
            if (mini_strlen(args[count]) > 0) {
                count++;
            }
            start = i + 1;
        }
        i++;
    }
    
    /* Dernier argument */
    if (start < i) {
        args[count] = &str[start];
        trim(args[count]);
        if (mini_strlen(args[count]) > 0) {
            count++;
        }
    }
    
    args[count] = NULL;
    return count;
}

/* Fonction pour parser la ligne de commande */
static int parse_command(char* line, char** args) {
    return split_string(line, args, ' ');
}

/* ===== COMMANDES INTERNES ===== */

/* mini_cd : change le répertoire courant */
static int mini_cd(char* path) {
    if (path == NULL) {
        /* Si pas d'argument, aller au home */
        path = mini_getenv("HOME");
        if (path == NULL) {
            mini_printf("mini_cd: HOME not set\n");
            return -1;
        }
    }
    
    if (chdir(path) == -1) {
        mini_perror("mini_cd");
        return -1;
    }
    
    return 0;
}

/* mini_env : affiche les variables d'environnement */
static int mini_env(void) {
    int i = 0;
    
    while (environ[i] != NULL) {
        mini_printf(environ[i]);
        mini_printf("\n");
        i++;
    }
    
    return 0;
}

/* mini_getenv : affiche la valeur d'une variable d'environnement */
static int mini_getenv_cmd(char* var) {
    if (var == NULL) {
        mini_printf("mini_getenv: missing variable name\n");
        return -1;
    }
    
    char* value = mini_getenv(var);
    if (value == NULL) {
        mini_printf("mini_getenv: variable not found\n");
        return -1;
    }
    
    mini_printf(value);
    mini_printf("\n");
    return 0;
}

/* mini_export : ajoute une variable à l'environnement */
static int mini_export(char* var_value) {
    if (var_value == NULL) {
        mini_printf("mini_export: missing variable=value\n");
        return -1;
    }
    
    /* Vérifier le format variable=valeur */
    int i = 0;
    while (var_value[i] != '\0' && var_value[i] != '=') {
        i++;
    }
    
    if (var_value[i] != '=') {
        mini_printf("mini_export: invalid format (use variable=value)\n");
        return -1;
    }
    
    /* putenv prend une chaîne "variable=valeur" */
    if (mini_setenv(var_value) != 0) {
        mini_perror("mini_export");
        return -1;
    }
    
    return 0;
}

/* Vérifie si c'est une commande interne */
static int is_builtin(char* cmd) {
    if (cmd == NULL) return 0;
    
    if (mini_strcmp(cmd, "cd") == 0) return 1;
    if (mini_strcmp(cmd, "env") == 0) return 1;
    if (mini_strcmp(cmd, "getenv") == 0) return 1;
    if (mini_strcmp(cmd, "export") == 0) return 1;
    if (mini_strcmp(cmd, "exit") == 0) return 1;
    
    return 0;
}

/* Exécute une commande interne */
static int execute_builtin(char** args) {
    if (args[0] == NULL) return 0;
    
    if (mini_strcmp(args[0], "cd") == 0) {
        return mini_cd(args[1]);
    }
    else if (mini_strcmp(args[0], "env") == 0) {
        return mini_env();
    }
    else if (mini_strcmp(args[0], "getenv") == 0) {
        return mini_getenv_cmd(args[1]);
    }
    else if (mini_strcmp(args[0], "export") == 0) {
        return mini_export(args[1]);
    }
    else if (mini_strcmp(args[0], "exit") == 0) {
        mini_printf("Exiting mini_shell...\n");
        mini_exit(0);
    }
    
    return -1;
}

/* ===== GESTION DES REDIRECTIONS ===== */

typedef struct {
    char* cmd_args[MAX_ARGS];
    char* input_file;
    char* output_file;
    char* error_file;
    int append_output;      /* 1 si >> */
    int append_error;       /* 1 si 2>> */
    int background;         /* 1 si & */
} command_t;

/* Parse les redirections dans la commande */
static void parse_redirections(char* line, command_t* cmd) {
    char buffer[MAX_LINE];
    int i = 0, j = 0;
    
    /* Initialisation */
    cmd->input_file = NULL;
    cmd->output_file = NULL;
    cmd->error_file = NULL;
    cmd->append_output = 0;
    cmd->append_error = 0;
    cmd->background = 0;
    
    /* Copier la ligne */
    while (line[i] != '\0' && i < MAX_LINE - 1) {
        buffer[i] = line[i];
        i++;
    }
    buffer[i] = '\0';
    
    /* Chercher les redirections et le & */
    i = 0;
    j = 0;
    
    while (buffer[i] != '\0') {
        /* Redirection de sortie >> */
        if (buffer[i] == '>' && buffer[i+1] == '>') {
            buffer[i] = '\0';
            i += 2;
            while (buffer[i] == ' ') i++;
            cmd->output_file = &buffer[i];
            cmd->append_output = 1;
            while (buffer[i] != '\0' && buffer[i] != ' ' && buffer[i] != '>' && buffer[i] != '&') i++;
            if (buffer[i] != '\0') {
                buffer[i] = '\0';
                i++;
            }
            continue;
        }
        /* Redirection d'erreur 2>> */
        else if (buffer[i] == '2' && buffer[i+1] == '>' && buffer[i+2] == '>') {
            buffer[i] = '\0';
            i += 3;
            while (buffer[i] == ' ') i++;
            cmd->error_file = &buffer[i];
            cmd->append_error = 1;
            while (buffer[i] != '\0' && buffer[i] != ' ' && buffer[i] != '>' && buffer[i] != '&') i++;
            if (buffer[i] != '\0') {
                buffer[i] = '\0';
                i++;
            }
            continue;
        }
        /* Redirection d'erreur 2> */
        else if (buffer[i] == '2' && buffer[i+1] == '>') {
            buffer[i] = '\0';
            i += 2;
            while (buffer[i] == ' ') i++;
            cmd->error_file = &buffer[i];
            cmd->append_error = 0;
            while (buffer[i] != '\0' && buffer[i] != ' ' && buffer[i] != '>' && buffer[i] != '&') i++;
            if (buffer[i] != '\0') {
                buffer[i] = '\0';
                i++;
            }
            continue;
        }
        /* Redirection de sortie > */
        else if (buffer[i] == '>') {
            buffer[i] = '\0';
            i++;
            while (buffer[i] == ' ') i++;
            cmd->output_file = &buffer[i];
            cmd->append_output = 0;
            while (buffer[i] != '\0' && buffer[i] != ' ' && buffer[i] != '>' && buffer[i] != '&') i++;
            if (buffer[i] != '\0') {
                buffer[i] = '\0';
                i++;
            }
            continue;
        }
        /* Background & */
        else if (buffer[i] == '&') {
            buffer[i] = '\0';
            cmd->background = 1;
            i++;
            continue;
        }
        
        line[j++] = buffer[i++];
    }
    line[j] = '\0';
    
    /* Parser les arguments de la commande */
    parse_command(line, cmd->cmd_args);
}

/* Cherche un exécutable dans le PATH */
static char* find_in_path(char* cmd) {
    static char full_path[512];
    struct stat st;
    
    /* Si la commande contient déjà un '/', c'est un chemin absolu/relatif */
    int i = 0;
    while (cmd[i] != '\0') {
        if (cmd[i] == '/') {
            return cmd;  /* Chemin complet fourni */
        }
        i++;
    }
    
    /* Récupérer le PATH */
    char* path_env = mini_getenv("PATH");
    if (path_env == NULL) {
        /* PATH par défaut si non défini */
        path_env = "/usr/local/bin:/usr/bin:/bin:/usr/local/sbin:/usr/sbin:/sbin";
    }
    
    /* Copier PATH pour ne pas le modifier */
    char path_copy[2048];
    mini_strcpy(path_env, path_copy);
    
    /* Parcourir chaque répertoire du PATH */
    int start = 0;
    int pos = 0;
    
    while (1) {
        /* Trouver le prochain ':' ou fin de chaîne */
        while (path_copy[pos] != ':' && path_copy[pos] != '\0') {
            pos++;
        }
        
        /* Marquer la fin du répertoire actuel */
        char saved = path_copy[pos];
        path_copy[pos] = '\0';
        
        /* Construire le chemin complet */
        int j = 0;
        int k = start;
        
        /* Copier le répertoire */
        while (path_copy[k] != '\0') {
            full_path[j++] = path_copy[k++];
        }
        
        /* Ajouter un '/' si nécessaire */
        if (j > 0 && full_path[j-1] != '/') {
            full_path[j++] = '/';
        }
        
        /* Ajouter le nom de la commande */
        i = 0;
        while (cmd[i] != '\0') {
            full_path[j++] = cmd[i++];
        }
        full_path[j] = '\0';
        
        /* Vérifier si le fichier existe et est exécutable */
        if (stat(full_path, &st) == 0) {
            /* Vérifier que c'est un fichier régulier et qu'il est exécutable */
            if (S_ISREG(st.st_mode) && (st.st_mode & S_IXUSR)) {
                return full_path;
            }
        }
        
        /* Restaurer et passer au répertoire suivant */
        if (saved == '\0') {
            break;
        }
        
        path_copy[pos] = saved;
        pos++;
        start = pos;
    }
    
    return cmd;  /* Non trouvé, retourner tel quel */
}

/* Applique les redirections */
static int apply_redirections(command_t* cmd) {
    /* Redirection de sortie */
    if (cmd->output_file != NULL) {
        int flags = O_WRONLY | O_CREAT;
        if (cmd->append_output) {
            flags |= O_APPEND;
        } else {
            flags |= O_TRUNC;
        }
        
        int fd = open(cmd->output_file, flags, 0644);
        if (fd < 0) {
            mini_perror("open output");
            return -1;
        }
        
        if (dup2(fd, 1) < 0) {
            mini_perror("dup2 output");
            close(fd);
            return -1;
        }
        close(fd);
    }
    
    /* Redirection d'erreur */
    if (cmd->error_file != NULL) {
        int flags = O_WRONLY | O_CREAT;
        if (cmd->append_error) {
            flags |= O_APPEND;
        } else {
            flags |= O_TRUNC;
        }
        
        int fd = open(cmd->error_file, flags, 0644);
        if (fd < 0) {
            mini_perror("open error");
            return -1;
        }
        
        if (dup2(fd, 2) < 0) {
            mini_perror("dup2 error");
            close(fd);
            return -1;
        }
        close(fd);
    }
    
    return 0;
}

/* Exécute une commande externe */
static int execute_external(command_t* cmd) {
    pid_t pid;
    int status;
    
    pid = fork();
    
    if (pid < 0) {
        mini_perror("fork");
        return -1;
    }
    
    if (pid == 0) {
        /* Processus fils */
        
        /* Appliquer les redirections */
        if (apply_redirections(cmd) < 0) {
            mini_exit(1);
        }
        
        /* Chercher la commande dans le PATH si nécessaire */
        char* full_cmd = find_in_path(cmd->cmd_args[0]);
        
        
        /* Utiliser execv  */
        execv(full_cmd, cmd->cmd_args);
        
        /* Si on arrive ici, execv a échoué */
        mini_printf("Failed to execute: ");
        mini_printf(full_cmd);
        mini_printf("\n");
        mini_perror("execv");
        mini_exit(1);
    }
    else {
        /* Processus père */
        
        if (cmd->background) {
            /* En arrière-plan, ne pas attendre */
            mini_printf("[Background] PID: ");
            char pid_str[20];
            int i = 0;
            int tmp = pid;
            
            if (tmp == 0) {
                pid_str[0] = '0';
                pid_str[1] = '\0';
            } else {
                int digits[20];
                int num_digits = 0;
                
                while (tmp > 0) {
                    digits[num_digits++] = tmp % 10;
                    tmp /= 10;
                }
                
                while (num_digits > 0) {
                    pid_str[i++] = '0' + digits[--num_digits];
                }
                pid_str[i] = '\0';
            }
            
            mini_printf(pid_str);
            mini_printf("\n");
            
            return 0;
        } else {
            /* Attendre la fin du processus fils */
            if (waitpid(pid, &status, 0) < 0) {
                mini_perror("waitpid");
                return -1;
            }
            
            if (WIFEXITED(status)) {
                return WEXITSTATUS(status);
            }
            
            return -1;
        }
    }
    
    return 0;
}

/* Charge le fichier ~/.mini_bashrc */
static void load_bashrc(void) {
    char* home = mini_getenv("HOME");
    if (home == NULL) {
        return;
    }
    
    char bashrc_path[512];
    mini_strcpy(home, bashrc_path);
    
    /* Ajouter "/.mini_bashrc" */
    int len = mini_strlen(bashrc_path);
    char* suffix = "/.mini_bashrc";
    int i = 0;
    while (suffix[i] != '\0') {
        bashrc_path[len + i] = suffix[i];
        i++;
    }
    bashrc_path[len + i] = '\0';
    
    /* Essayer d'ouvrir le fichier */
    MYFILE* f = mini_fopen(bashrc_path, 'r');
    if (f == NULL) {
        /* Le fichier n'existe pas, ce n'est pas une erreur */
        return;
    }
    
    mini_printf("Loading ~/.mini_bashrc...\n");
    
    /* Lire et exécuter chaque ligne */
    char line[MAX_LINE];
    int pos = 0;
    int c;
    
    while ((c = mini_fgetc(f)) != -1) {
        if (c == '\n') {
            line[pos] = '\0';
            
            /* Ignorer les lignes vides et les commentaires */
            if (pos > 0 && line[0] != '#') {
                command_t cmd;
                char line_copy[MAX_LINE];
                mini_strcpy(line, line_copy);
                
                parse_redirections(line_copy, &cmd);
                
                if (cmd.cmd_args[0] != NULL) {
                    if (is_builtin(cmd.cmd_args[0])) {
                        execute_builtin(cmd.cmd_args);
                    } else {
                        execute_external(&cmd);
                    }
                }
            }
            
            pos = 0;
        } else if (pos < MAX_LINE - 1) {
            line[pos++] = (char)c;
        }
    }
    
    mini_fclose(f);
    mini_printf("~/.mini_bashrc loaded.\n\n");
}

/* ===== BOUCLE PRINCIPALE DU SHELL ===== */

void mini_shell(void) {
    char line[MAX_LINE];
    command_t cmd;
    
    mini_printf("====================================\n");
    mini_printf("   Mini Shell - Type 'exit' to quit\n");
    mini_printf("====================================\n\n");
    
    /* Charger le fichier bashrc */
    load_bashrc();
    
    while (1) {
        /* Afficher le prompt */
        mini_printf("mini_shell> ");
        
        /* Lire la commande */
        int n = mini_scanf(line, MAX_LINE);
        
        if (n <= 0) {
            continue;
        }
        
        /* Ignorer les lignes vides */
        trim(line);
        if (mini_strlen(line) == 0) {
            continue;
        }
        
        /* Parser les redirections */
        char line_copy[MAX_LINE];
        mini_strcpy(line, line_copy);
        parse_redirections(line_copy, &cmd);
        
        /* Vérifier si la commande existe */
        if (cmd.cmd_args[0] == NULL) {
            continue;
        }
        
        /* Exécuter la commande */
        if (is_builtin(cmd.cmd_args[0])) {
            execute_builtin(cmd.cmd_args);
        } else {
            execute_external(&cmd);
        }
    }
}

/* Point d'entrée principal */
int main(void) {
    mini_shell();
    return 0;
}