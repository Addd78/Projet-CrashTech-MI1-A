# Crash Tech

Programme en C qui analyse un fichier CSV d'accidents de la route (France, 2005 à 2024) depuis le terminal.

## Comment ça fonctionne

Le programme se lance avec un mode et un fichier CSV. Le fichier contient une ligne par victime. Chaque mode lit le fichier et range les données dans une structure différente.

- YEAR_DATA : tableau statique (une case par année). Affiche, pour l'année choisie, le nombre d'accidents et le nombre de victimes par gravité (indemne, tué, blessé grave, blessé léger). On tape 1 pour consulter une année et 0 pour quitter.
- AGE_DATA : liste chaînée (un maillon par âge). Affiche la répartition des âges en pourcentage, avec des filtres par genre et par type d'usager (conducteur, passager, piéton). On tape -1 pour quitter.
- CRASH_DATA : arbre AVL. On donne une année et un identifiant, et le programme affiche l'accident avec ses véhicules et les victimes de chaque véhicule. On tape q pour quitter.

## Compilation et lancement

    make
    ./crashTech YEAR_DATA data.csv
    ./crashTech AGE_DATA data.csv
    ./crashTech CRASH_DATA data.csv

## Les fichiers

- main.c : lit les arguments et lance le mode demandé.
- year_data.c / .h : mode YEAR_DATA (tableau par année).
- age_data.c / .h : mode AGE_DATA (liste chaînée par âge).
- crash_data.c / .h : mode CRASH_DATA (questions à l'utilisateur et affichage de l'accident).
- csv_loader.c / .h : lecture et vérification du fichier CSV pour CRASH_DATA.
- avl.c / .h : arbre AVL des accidents (insertion, recherche, rotations).
- crash.c / .h : accidents, véhicules et victimes (listes chaînées).
- util.c / .h : affichage des erreurs et arrêt du programme.
- Makefile : compilation.

## Auteurs

- Adel CHAOUCHI
- Mehdi El kharroubi
- Sayfeddine Kadraoui
