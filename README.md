# mini-glibC : mini bibliothèque C et mini shell

TP de programmation système (janvier 2026) : réécriture d'un sous-ensemble de la libc au-dessus des appels système, puis construction de commandes Unix et d'un shell avec cette bibliothèque.

## Contenu

| Fichier | Rôle |
|---|---|
| `mini_lib.h` | En-têtes de toutes les fonctions |
| `mini_memory.c` | Gestion mémoire : `calloc`, `realloc`, `free`, `exit` |
| `mini_string.c` | Chaînes et affichage : `printf`, `scanf`, `strlen`, etc. |
| `mini_io.c` | Entrées/sorties bufferisées : `fopen`, `fread`, `fwrite`, etc. |
| `mini_commande.c` | Fonctions des commandes système |
| `mini_shell.c` | Shell avec redirections et commandes internes |
| `main.c` | Programme de test de la bibliothèque |

Commandes réimplémentées : `touch`, `cp`, `echo`, `cat`, `head`, `tail`, `grep`, `wc`, `ls`, `chmod`, `ln`, `mkdir`, `mv`, `rm`, `rmdir`, `quickdiff`.

## Compilation et exécution

```bash
make                # compile la bibliothèque, main_test, mini_shell et les commandes
./main_test         # teste les fonctions de la bibliothèque
./mini_shell        # lance le shell
./mini_cat fichier.txt
```

Options de compilation : `gcc -Wall -Wextra -g`.

## Choix de conception

- **Libération mémoire** : `calloc` met la zone à zéro pour ne pas laisser de données résiduelles (sécurité) ; `free` marque seulement la zone comme réutilisable, sans l'effacer.
- **Buffer d'affichage** : une chaîne sans `\n` reste dans le buffer tant qu'il n'est pas plein, et est perdue si le programme se termine sans vidage.
- **`mini_scanf`** : si la saisie remplit `size_buffer - 1` caractères, le `\n` reste dans l'entrée standard et provoque une lecture vide au prochain appel.
- **Chaînes** : `strcpy` ne vérifie pas la taille de destination (risque de dépassement de tampon) et `strcmp` plante sur un pointeur NULL ; les versions du projet ajoutent des vérifications de paramètres et une limite de taille.
- **Fichiers** : un fichier encore ouvert en fin de programme perd le contenu de son buffer d'écriture s'il n'a pas été vidé.

## Benchmark de `cp`

```bash
dd if=/dev/urandom of=bench_file bs=1M count=100
time ./mini_cp bench_file copie.dat      # version de la bibliothèque
time ./mycp_td bench_file copie.dat      # version de référence du TD
```

## Auteure

Diallo Fatoumata Binta
