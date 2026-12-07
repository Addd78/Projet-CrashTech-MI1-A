#ifndef YEAR_H
#define YEAR_H

#include <stdio.h>

#define ANNEE_DEBUT 2005

typedef struct {
    int mort;
    int blesse_leger;
    int blesse_grave;
    int indemne; 
} severite;


typedef struct {
    int nb_accident;
    //int année;
    severite SEVERITE;
} stat_year;

int import_annee(FILE*fichier,stat_year nombre[20]);

void afficher_annee(stat_year nombre[20]);

int main_year(char nom_fichier[]);

#endif

