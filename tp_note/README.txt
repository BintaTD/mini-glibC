==============================================
TP Programmation Système - Mini-GLIBC & Shell
==============================================

Auteur: Diallo Fatoumata Binta
Date: 16 Janvier 2026


==============================================
STRUCTURE DU PROJET
==============================================

src/
  ├── mini_lib.h          - En-têtes de toutes les fonctions
  ├── mini_memory.c       - Gestion mémoire (calloc,realloc, free, exit)
  ├── mini_string.c       - Gestion chaînes (printf, scanf, strlen, etc..)
  ├── mini_io.c           - Gestion I/O bufferisée (fopen, fread, fwrite, etc..)
  ├── mini_commande.c     - Commandes système (touch, cp, cat, wc, ls, etc..)
  ├── mini_shell.c        - Shell avec redirections et commandes internes
  └── main.c              - Programme de test pour toutes les fonctions

==============================================
COMPILATION
==============================================

Pour compiler le programme:
  make

Pour executer le main :
  ./main
Pour executer le shell:
./mini_shell

==============================================
RÉPONSES AUX QUESTIONS
==============================================

Exercice 5:  Pour éviter d'avoir des données résiduelles en mémoire (sécurité)

Exercice 6: Non, elle marque juste la zone comme disponible pour réutilisation

Exercice 17: Lorsqu'on affiche une chaîne sans saut de ligne (\n) et que le buffer n'est pas plein,
             le contenu du buffer reste en mémoire et n'est jamais affiché à l'écran. Les données sont perdues à la fin du programme.

Exercice 20: Si le nombre de caractères saisis est égal à size_buffer - 1, le caractère \n n'est pas lu 
             et reste dans le buffer d'entrée standard. Au prochain appel à mini_scanf(), ce \n sera lu immédiatement, causant une lecture vide.

Exercice 22 : - strcpy : pas de vérification de la taille destination (buffer overflow)
              - strcmp : crash si pointeurs NULL
              - Solution : vérifications des paramètres + limitation de taille

Exercice 34: Si le programme se termine alors qu'un fichier a été ouvert et que son buffer d'écriture n'est pas plein, 
             les données présentes dans buffer_write ne sont jamais écrites sur le disque et sont perdues.
            
Exercice 40: Pour benchmarquer ma commande cp:
             On crée un fichier volumineux: dd if=/dev/urandom of=bench_file bs=1M count=100
             Lancer la mesure : time ./mini_cp test_bench.dat copie.dat
             Comparer avec la commande système : time ./mycp_td test_bench.dat copie.dat
             


==============================================
FONCTIONNALITÉS IMPLÉMENTÉES
==============================================

BIBLIOTHÈQUE (mini_lib.h) :
✓ mini_calloc      - Allocation mémoire avec sbrk
✓ mini_free        - Libération logique de mémoire
✓ mini_exit        - Terminaison avec flush des buffers
✓ mini_printf      - Affichage bufferisé
✓ mini_scanf       - Lecture depuis stdin
✓ mini_strlen      - Longueur de chaîne
✓ mini_strcpy      - Copie de chaîne
✓ mini_strcmp      - Comparaison de chaînes
✓ mini_perror      - Affichage d'erreur avec errno
✓ mini_getenv      - Récupération variable d'environnement
✓ mini_setenv      - Définition variable d'environnement
✓ mini_fopen       - Ouverture fichier (modes r/w/b/a)
✓ mini_fread       - Lecture bufferisée
✓ mini_fwrite      - Écriture bufferisée
✓ mini_fclose      - Fermeture avec flush
✓ mini_fflush      - Vidage buffer
✓ mini_fgetc       - Lecture caractère
✓ mini_fputc       - Écriture caractère

COMMANDES SYSTÈME :
✓ mini_touch       - Création fichier vide
✓ mini_cp          - Copie de fichier
✓ mini_echo        - Affichage texte
✓ mini_cat         - Affichage contenu fichier
✓ mini_head        - N premières lignes
✓ mini_tail        - N dernières lignes
✓ mini_clean       - Remise à zéro fichier
✓ mini_grep        - Recherche dans fichier
✓ mini_wc          - Comptage de MOTS (corrigé)
✓ mini_ls          - Listing détaillé (type ls -l)
✓ mini_chmod       - Changement permissions
✓ mini_ln          - Création lien symbolique
✓ mini_quickdiff   - Comparaison de fichiers
✓ mini_mkdir       - Création répertoire
✓ mini_mv          - Déplacement/renommage
✓ mini_rm          - Suppression fichier
✓ mini_rmdir       - Suppression répertoire vide

SHELL (mini_shell) :
✓ Boucle interactive avec prompt
✓ Exécution commandes externes (fork + execv)
✓ Recherche dans PATH
✓ Commandes internes :
  - cd      : changement répertoire
  - env     : affichage environnement
  - getenv  : affichage variable
  - export  : ajout variable
  - exit    : quitter le shell
✓ Redirections :
  - >       : sortie standard
  - >>      : sortie standard (append)
  - 2>      : erreur standard
  - 2>>     : erreur standard (append)
✓ Background (&)
✓ Chargement ~/.mini_bashrc au démarrage

==============================================
FONCTIONS SUPPLEMENTAIRE
==============================================
✓ mini_realloc:      -Permet de redimensionner une zone mémoire déjà allouée tout en conservant les données existantes.
✓ merge_free_blocks: -Une fonction interne (static) qui fusionne les blocs mémoire libres contigus pour réduire la fragmentation.
✓int_to_string:      -Convertit un entier en chaîne de caractères (indispensable pour afficher les résultats de wc ou les erreurs sans printf standard).
✓mini_atoi:          -Convertit une chaîne en entier (essentiel pour lire le paramètre -n des commandes head et tail).
✓mini_setenv:        -Permet d'ajouter ou de modifier une variable d'environnement, utilisée par la commande export du shell.

==============================================
POINTS TECHNIQUES IMPORTANTS
==============================================

1. AUCUNE fonction GLIBC n'est utilisée (uniquement appels système)
2. Gestion propre des erreurs avec mini_perror
3. Buffering I/O pour optimiser les performances
4. Liste chaînée pour la gestion mémoire et fichiers ouverts
5. Flush automatique à la terminaison (mini_exit)
6. mini_setenv implémenté sans putenv (manipulation directe d'environ)
7. mini_wc compte les mots (pas les lignes)

==============================================
TESTS
==============================================

Le fichier main.c contient des tests exhaustifs pour :
- Toutes les fonctions mémoire
- Toutes les fonctions de chaînes
- Toutes les fonctions I/O
- Toutes les commandes système
