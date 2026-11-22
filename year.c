#include <stdio.h>

#define ANNEE_DEBUT 2005

FILE*fichier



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

ligne

fgets(ligne,sizeof(ligne),fichier_a_mettre);


int import_année(){

int annee_lu=2018;

if(annee_lu<2005||annee_lu>2024){
    printf("année non traité dans ces stats");
    return -1;
}


i=annee_lu-ANNEE_DEBUT;

return i;
}


stat_year nombre[20]={0};

int main(){
    
    fichier=fopen(,"r");
}

