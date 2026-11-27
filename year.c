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

stat_year nombre[20]={0};

char ligne[900];
int annee_lu;
    int num_acc;
    int sever;

while(fgets(ligne,sizeof(ligne),fichier_a_mettre)!=NULL){
        sscanf(ligne, "%d;%d;;;%d", &annee_lu, &num_acc,&sever);


if(annee_lu<2005||annee_lu>2024){
    printf("année non traité dans ces stats");
    return -1;
}


i=annee_lu-ANNEE_DEBUT;

if(sever==1){
         nombre[i].severite.indemne++;
           }
           if(sevr==2){
              nombre[i].severite.mort++; 
           }
           if(sever==3){
               nombre[i].severite.blesse_grave++;
           }
           if(sever==4){
               nombre[i].severite.blesse_grave++;
           }
    
           
}




int main() {

    
    FILE *fichier = fopen("data.csv", "r");

    if (fichier == NULL) {
        printf("Problème d'ouverture\n");
        return 1;
    }

    import_annee(fichier);

    fclose(fichier);

    return 0;
}

