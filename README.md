# Pipex

`Pipex` est un projet qui a pour but de faire comprendre en détail le fonctionnement des pipes (`|`) et des redirections en C. Le programme doit reproduire le comportement de la commande shell suivante :
`< infile cmd1 | cmd2 > outfile`

## Concepts Clés

*   **Processus:** Création de processus enfants avec `fork()`.
*   **Pipes:** Communication inter-processus à l'aide de `pipe()`. La sortie standard d'un processus devient l'entrée standard du suivant.
*   **Redirections:** Gestion des descripteurs de fichiers (`file descriptors`) pour lire depuis un fichier d'entrée (`infile`) et écrire dans un fichier de sortie (`outfile`).
*   **Exécution de Commandes:** Utilisation de `execve()` pour exécuter les commandes passées en argument.
*   **Gestion des Erreurs:** Gestion propre des erreurs pour chaque appel système.

## Utilisation

1.  **Compiler le projet :**
    ```bash
    make
    ```
2.  **Lancer le programme :**
    ```bash
    ./pipex infile "cmd1" "cmd2" outfile
    ```
    **Exemple :**
    ```bash
    ./pipex infile "ls -l" "wc -l" outfile
    ```
    Cette commande devrait avoir le même résultat que :
    `< infile ls -l | wc -l > outfile`
