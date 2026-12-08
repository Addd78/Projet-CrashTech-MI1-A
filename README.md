# Crash Tech

Programme en C qui analyse un fichier CSV d'**accidents de la route** (France, 2005 à 2024) depuis le terminal : statistiques par année, pyramide des âges et recherche d'un accident précis.

![C](https://img.shields.io/badge/C-C11-blue?logo=c&logoColor=white)
![GCC](https://img.shields.io/badge/GCC-Makefile-orange)
![Plateformes](https://img.shields.io/badge/Windows%20%7C%20Linux-MinGW%20%7C%20gcc-lightgrey)

---

## Sommaire

- [Fonctionnalités](#fonctionnalités)
- [Installation](#installation)
- [Utilisation](#utilisation)
- [Fichier de données](#fichier-de-données)
- [Structure du projet](#structure-du-projet)
- [Choix techniques](#choix-techniques)
- [Limites connues](#limites-connues)
- [Auteurs](#auteurs)

---

## Fonctionnalités

Le programme se lance avec un **mode** et un **fichier CSV**. Chaque mode utilise une structure de données différente, imposée par le sujet.

| Mode | Structure | Rôle |
|---|---|---|
| `YEAR_DATA` | Tableau statique (une case par année) | Nombre d'accidents et de victimes par gravité, pour une année choisie |
| `AGE_DATA` | Liste chaînée (un maillon par âge) | Pyramide des âges en pourcentages, avec filtres |
| `CRASH_DATA` | Arbre AVL → liste de véhicules → liste de victimes | Récapitulatif complet d'un accident recherché par année et identifiant |

### 📊 YEAR_DATA : statistiques par année
- Le tableau contient 20 cases, de 2005 à 2024
- Un menu permet de consulter autant d'années que souhaité, puis de quitter
- Pour l'année choisie : nombre d'accidents, puis nombre de victimes indemnes, tuées, blessées graves et blessées légères

### 👥 AGE_DATA : pyramide des âges
- Un maillon de liste chaînée par âge rencontré dans le fichier
- Répartition en pourcentage de chaque âge, affichée sous forme de barres
- Filtres au choix : genre (tous, hommes, femmes) et type d'usager (tous, conducteur, passager, piéton)
- Exemple : la répartition des âges des femmes piétonnes

### 🌳 CRASH_DATA : recherche d'un accident
- Les accidents sont rangés dans un **arbre AVL** : retrouver un accident parmi plus d'1,3 million demande une vingtaine de comparaisons
- La clé d'un accident mélange l'année et l'identifiant : l'accident 1 de 2005 a la clé `200500000001`
- Chaque accident contient la liste de ses véhicules (triée par identifiant) avec leur trajet, et chaque véhicule la liste de ses victimes (type, âge, genre, gravité)
- Message clair si aucun accident ne correspond à la recherche

### 🛡️ Fiabilité
- Fichier vérifié pendant la lecture, avec un message d'erreur explicite en cas de problème
- Erreur d'arguments ou fichier introuvable : message puis arrêt propre (code de retour 1)
- Mémoire libérée en fin de programme normal
- Aucune erreur mémoire détectée par `valgrind` sur les petits fichiers fournis

---

## Installation

### Prérequis
- Un compilateur C : **GCC** (MinGW sous Windows)
- L'utilitaire **make** (`mingw32-make` avec MinGW)

### Compilation

Récupère le projet, ouvre un terminal à la racine du dossier, puis compile :

```bash
git clone https://github.com/Addd78/Projet-CrashTech-MI1-A.git
cd Projet-CrashTech-MI1-A
make
```

Sous Windows avec MinGW :

```bash
mingw32-make
```

Le Makefile détecte tout seul le système : l'exécutable s'appelle `crashTech` sous Linux et `crashTech.exe` sous Windows.

### Commandes du Makefile

| Commande | Description |
|---|---|
| `make` | Compile le programme |
| `make clean` | Supprime les fichiers objets et l'exécutable |

---

## Utilisation

```bash
./crashTech <MODE> <fichier.csv>
```

Sous Windows : `crashTech.exe <MODE> <fichier.csv>`.

```bash
./crashTech YEAR_DATA data.csv
./crashTech AGE_DATA data.csv
./crashTech CRASH_DATA data.csv
```

> Les fichiers de données ne sont pas inclus dans le dépôt (ils pèsent jusqu'à 90 Mo). Place ton fichier CSV à côté de l'exécutable, ou donne son chemin complet entre guillemets s'il contient des espaces.

### Exemple : CRASH_DATA

Après le chargement, le programme demande l'année puis l'identifiant de l'accident. Taper `q` à n'importe quelle question quitte le programme.

```
10 accidents chargés.

Année (q pour quitter) : 2005
Identifiant : 1

Accident 2005-1

Véhicule 1 - trajet : domicile - travail
  - Conducteur, 29 ans, homme, blessé léger

Véhicule 2 - trajet : courses
  - Conducteur, 37 ans, femme, blessé grave
  - Passager, 41 ans, homme, indemne
```

### Exemple : AGE_DATA

```
Genre: 0 = tous, 1 = hommes, 2 = femmes
Type: 0 = tous, 1 = conducteur, 2 = passager, 3 = pieton
  1 ans :   2.22 % ###########
  4 ans :   2.22 % ###########
  ...
```

### Messages d'erreur

| Situation | Résultat |
|---|---|
| Mauvais nombre d'arguments | Affiche l'usage, code de retour 1 |
| Mode inconnu | Message d'erreur et usage, code de retour 1 |
| Fichier introuvable | Message d'erreur, code de retour 1 |

---

## Fichier de données

Le fichier CSV contient **une ligne par victime**, avec 9 colonnes séparées par des `;`. La première ligne est l'en-tête.

| Colonne | Contenu | Valeurs |
|---|---|---|
| `year` | Année de l'accident | 2005 à 2024 |
| `collision_id` | Identifiant de l'accident | nombre entier |
| `vehicle_id` | Identifiant du véhicule | nombre entier |
| `location` | Position dans le véhicule | 1 conducteur, 2 passager avant, 10 piéton, autre |
| `user_type` | Type d'usager | 1 conducteur, 2 passager, 3 piéton |
| `severity` | Gravité | 1 indemne, 2 tué, 3 blessé grave, 4 blessé léger |
| `gender` | Genre | 1 homme, 2 femme, autre si non relevé |
| `birth_year` | Année de naissance | 0 = inconnue |
| `purpose` | Type de trajet | 1 domicile-travail, 2 domicile-école, 3 courses, 4 professionnel, 5 loisirs, 6 et plus autres |

Les données viennent de l'Observatoire National Interministériel de la Sécurité Routière : **1 286 097 accidents** et près de 2,9 millions de lignes pour le gros fichier.

---

## Structure du projet

```
Projet-CrashTech-MI1-A/
├── main.c                  # Point d'entrée : lit les arguments et lance le mode
├── year_data.c / .h        # Mode YEAR_DATA : tableau statique par année
├── age_data.c / .h         # Mode AGE_DATA : liste chaînée par âge
├── crash_data.c / .h       # Mode CRASH_DATA : questions et affichage
├── csv_loader.c / .h       # Lecture et vérification du fichier CSV (CRASH_DATA)
├── avl.c / .h              # Arbre AVL : insertion, recherche, rotations
├── crash.c / .h            # Accidents, véhicules et victimes
├── util.c / .h             # Affichage des erreurs fatales
├── Makefile                # Compilation (Windows et Linux)
└── README.md
```

---

## Choix techniques

- **Langage** : C11, compilé avec `-Wall -Wextra -Wpedantic -O2`
- **Modules** : un couple `.c` / `.h` par rôle, avec protection contre les inclusions multiples
- **Clé de l'AVL** : `année × 100 000 000 + identifiant`, stockée dans un `long long`, ce qui évite de comparer des chaînes
- **Arbre équilibré** : la différence de hauteur entre deux sous-arbres ne dépasse jamais 1, grâce aux 4 rotations
- **Listes** : véhicules triés par identifiant à l'insertion, victimes ajoutées en fin de liste
- **Mémoire** : types entiers de petite taille pour les champs numériques, et libération de tout ce qui a été alloué à la fin d'une exécution normale
- **Accents** : sous Windows, la console est passée en UTF-8 au démarrage pour afficher correctement les accents

---

## Limites connues

- `YEAR_DATA` s'arrête avec « erreur pour la severité » sur le gros fichier, qui contient 419 lignes de gravité 0
- `YEAR_DATA` compte le nombre d'accidents avec le plus grand identifiant de l'année, ce qui peut donner un nombre légèrement trop élevé si des identifiants manquent
- Les noms de variables et de fonctions de `YEAR_DATA` et `AGE_DATA` ne sont pas encore tous en français

---

## Auteurs

Projet réalisé par **Adel CHAOUCHI**, **Mehdi El kharroubi** et **Sayfeddine Kadraoui** (CY Tech, Pré-Ing 2, groupe MI1-A).

| Mode | Responsable |
|---|---|
| `CRASH_DATA` (AVL) | Adel CHAOUCHI |
| `YEAR_DATA` (tableau) | Mehdi El kharroubi |
| `AGE_DATA` (liste chaînée) | Sayfeddine Kadraoui |
