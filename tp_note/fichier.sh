#!/bin/bash

echo "=== Test des redirections du mini_shell ==="

# Lancer mini_shell et lui envoyer des commandes
./mini_shell << 'EOF'
# Test 1: Redirection simple
/bin/echo "Test 1: Redirection simple >" > test1.txt

# Test 2: Append
/bin/echo "Ligne 1" > test2.txt
/bin/echo "Ligne 2" >> test2.txt

# Test 3: Redirection erreur
/bin/ls fichier_inexistant 2> test3.txt

# Test 4: Combinaison
/bin/ls /bin /inexistant > test4_out.txt 2> test4_err.txt

# Test 5: Background
/bin/sleep 2 &
/bin/echo "Commande après background"

# Vérifier les résultats
/bin/cat test1.txt
/bin/cat test2.txt
/bin/cat test3.txt

exit
EOF

echo ""
echo "=== Vérification des fichiers créés ==="
ls -l test*.txt