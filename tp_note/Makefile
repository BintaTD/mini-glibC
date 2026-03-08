# Compilateur et options
CC = gcc
CFLAGS = -Wall -Wextra -g

# Fichiers sources de la bibliothèque
LIB_SOURCES = mini_memory.c mini_string.c mini_io.c mini_commande.c
LIB_OBJECTS = $(LIB_SOURCES:.c=.o)

# Liste de toutes les commandes système à compiler
COMMAND_PROGS = mini_touch mini_cp mini_echo mini_cat mini_head mini_tail mini_grep mini_wc mini_ls mini_chmod mini_ln mini_mkdir mini_mv mini_rm mini_rmdir mini_quickdiff

# Programmes principaux
PROGS = main_test mini_shell $(COMMAND_PROGS)

all: $(PROGS)

# Règle pour le programme de test global
main_test: main.o $(LIB_OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

# Règle pour le shell
mini_shell: mini_shell.o $(LIB_OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

# Règle générique pour chaque commande système (ex: mini_touch.c + lib -> mini_touch)
mini_%: mini_%.o $(LIB_OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

# Règle générique pour compiler les .c en .o
%.o: %.c mini_lib.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o

fclean: clean
	rm -f $(PROGS)

re: fclean all

.PHONY: all clean fclean re