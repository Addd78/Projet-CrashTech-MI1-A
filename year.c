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

void import_annee(FILE*fichier,stat_year nombre[20]){


char ligne[900];
int annee_lu;
    int num_acc;
    int sever;
int temp1,temp2,temp3;

    fgets(ligne,sizeof(ligne),fichier);
    
if(fgets(ligne,sizeof(ligne),fichier)==NULL){
printf("lecture impossible du fichier");
    return ;
}
    
while(fgets(ligne,sizeof(ligne),fichier)!=NULL){
        int resultat=sscanf(ligne, "%d;%d;%d;%d;%d;%d", &annee_lu,&num_acc,&temp1,&temp2,&temp3,&sever);

        if(resultat!=6){
            printf("le fichier n'a pas lu toutes les donnees");
            return;
        }


if(annee_lu<2005||annee_lu>2024){
    printf("année non traité dans ces stats");
    return ;
}


int i=annee_lu-ANNEE_DEBUT;

if(sever==1){
         nombre[i].SEVERITE.indemne++;
           }
           if(sever==2){
              nombre[i].SEVERITE.mort++; 
           }
           if(sever==3){
               nombre[i].SEVERITE.blesse_grave++;
           }
           if(sever==4){
               nombre[i].SEVERITE.blesse_leger++;
           }

    if(nombre[i].nb_accident<num_acc){
         nombre[i].nb_accident=num_acc;
           
        }

    }
}


int main() {

    stat_year nombre[20]={0};
    
    FILE *fichier = fopen("data.csv", "r");

    if (fichier == NULL) {
        printf("Problème d'ouverture\n");
        return 1;
    }

    import_annee(fichier,nombre);

    fclose(fichier);

    return 0;
}

