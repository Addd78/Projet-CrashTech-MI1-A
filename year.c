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

int import_annee(FILE*fichier,stat_year nombre[20]){


char ligne[900];
int annee_lu;
    int num_acc;
    int sever;
int temp1,temp2,temp3;

  
    
if(fgets(ligne,sizeof(ligne),fichier)==NULL){        //lit l'entete et verifie si ce n'est pas vide 
printf("lecture impossible du fichier");
    return 1;
}
    
while(fgets(ligne,sizeof(ligne),fichier)!=NULL){
        int resultat=sscanf(ligne, "%d;%d;%d;%d;%d;%d", &annee_lu,&num_acc,&temp1,&temp2,&temp3,&sever);

        if(resultat!=6){                                                //verifie si il n'y a pas au moins une donnée manquante
            printf("le fichier n'a pas lu toutes les donnees");
            return 1;
        }


if(annee_lu<2005||annee_lu>2024){                    //verifie si l'année recherchée est bien dans l'interval demandé
    printf("année non traité dans ces stats");
    return 1 ;
}


int i=annee_lu-ANNEE_DEBUT;        //calcul pour mettre l'année recherché dans le tableau

    if(sever>4||sever<=0){
        printf("erreur pour la severité");
        return 1;
    }

    if(num_acc<=0){
    printf("Erreur : numero d'accident invalide\n");
    return 1;
    }
        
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
    return 0;
}

void afficher_annee(stat_year nombre[20]){

    int annee_choisi;
    printf("choisir une année a rechercher");
   if (scanf("%d",&annee_choisi)!=1){
       printf("l'année choisi n'a pas pu etre lu correctement ");
        return ; }
       

    if(annee_choisi<2005||annee_choisi>2024){                    //verifie si l'année recherchée est bien dans l'interval demandé
    printf("année non traité dans ces stats");
    return ;
}
    
    int i=annee_choisi-ANNEE_DEBUT;                
    
      printf("année demandé:%d\n numero d'accidents:%d \n etat victime: ",annee_choisi,nombre[i].nb_accident);

    printf("nombre blessé grave:%d\n nombre blessé leger:%d\n nombre mort:%d\n nombre indemne:%d",nombre[i].SEVERITE.blesse_grave,nombre[i].SEVERITE.blesse_leger,nombre[i].SEVERITE.mort,nombre[i].SEVERITE.indemne);
    

}
    


int main_year(char nom_fichier[]) {

    stat_year nombre[20]={0};
    
    FILE *fichier = fopen("nom_fichier", "r");
    int choix;
    if (fichier == NULL) {
        printf("Problème d'ouverture\n");
        return 1;
    }

    if(import_annee(fichier,nombre)!=0){
    fclose(fichier);
    return 1;
    }

    while(1){
    
    printf("\n1 - Consulter une année\n");
    printf("0 - Quitter\n");

    if(scanf("%d",&choix)!=1){
    printf("Erreur de saisie\n");
    fclose(fichier);
    return 1;
}

    if(choix==1){
        afficher_annee(nombre);
    }
    else if(choix==0){
        break;
    }
    else{
        printf("Erreur : choix invalide\n");
    }
}
    fclose(fichier);

    return 0;
}

