#include <stdlib.h>
#include "crash.h"
#include "util.h"

// fabrique la cle d'un accident : 2005 et 1 donnent 200500000001
long long creer_cle(int annee, long id_collision)
{
    return annee * FACTEUR_CLE + id_collision;
}

// retrouve l'annee dans la cle (on enleve les 8 derniers chiffres)
int annee_de_cle(long long cle)
{
    return (int)(cle / FACTEUR_CLE);
}

// retrouve l'id de l'accident dans la cle (on garde les 8 derniers chiffres)
long id_de_cle(long long cle)
{
    return (long)(cle % FACTEUR_CLE);
}

// cree un accident vide avec cette cle
Accident *creer_accident(long long cle)
{
    Accident *accident = malloc(sizeof(Accident));

    if (accident == NULL) {
        erreur("memoire insuffisante (creation d'un accident)");
    }
    accident->cle = cle;
    accident->hauteur = 1;
    accident->vehicules = NULL;
    accident->gauche = NULL;
    accident->droite = NULL;
    return accident;
}

// libere toutes les victimes d'une liste
static void liberer_victimes(Victime *victime)
{
    Victime *suivante;

    while (victime != NULL) {
        suivante = victime->suivante;
        free(victime);
        victime = suivante;
    }
}

// libere l'accident avec ses vehicules et leurs victimes
void liberer_accident(Accident *accident)
{
    Vehicule *vehicule = accident->vehicules;
    Vehicule *suivant;

    while (vehicule != NULL) {
        suivant = vehicule->suivant;
        liberer_victimes(vehicule->victimes);
        free(vehicule);
        vehicule = suivant;
    }
    free(accident);
}

// cherche le vehicule qui a cet id, renvoie NULL s'il n'existe pas
Vehicule *chercher_vehicule(Accident *accident, int id)
{
    Vehicule *vehicule = accident->vehicules;

    while (vehicule != NULL) {
        if (vehicule->id == id) {
            return vehicule;
        }
        vehicule = vehicule->suivant;
    }
    return NULL;
}

// ajoute un vehicule a l'accident en gardant la liste triee par id
Vehicule *ajouter_vehicule(Accident *accident, int id, int trajet)
{
    Vehicule *nouveau = malloc(sizeof(Vehicule));
    Vehicule *precedent = NULL;
    Vehicule *courant = accident->vehicules;

    if (nouveau == NULL) {
        erreur("memoire insuffisante (creation d'un vehicule)");
    }
    nouveau->id = id;
    nouveau->trajet = trajet;
    nouveau->a_conducteur = 0;
    nouveau->victimes = NULL;

    while (courant != NULL && courant->id < id) {
        precedent = courant;
        courant = courant->suivant;
    }

    nouveau->suivant = courant;
    if (precedent == NULL) {
        accident->vehicules = nouveau;
    } else {
        precedent->suivant = nouveau;
    }
    return nouveau;
}

// met a jour le trajet du vehicule : celui du conducteur gagne, sinon on garde le premier connu
void maj_trajet(Vehicule *vehicule, int type_usager, int trajet)
{
    if (vehicule->a_conducteur == 1) {
        return;
    }
    if (type_usager == 1) {
        vehicule->trajet = trajet;
        vehicule->a_conducteur = 1;
    } else if (vehicule->trajet <= 0 && trajet > 0) {
        vehicule->trajet = trajet;
    }
}

// ajoute une victime a la fin de la liste du vehicule pour garder l'ordre du fichier
void ajouter_victime(Vehicule *vehicule, int annee_naissance, int type_usager, int gravite, int genre)
{
    Victime *nouvelle = malloc(sizeof(Victime));
    Victime *derniere;

    if (nouvelle == NULL) {
        erreur("memoire insuffisante (creation d'une victime)");
    }
    nouvelle->annee_naissance = annee_naissance;
    nouvelle->type_usager = type_usager;
    nouvelle->gravite = gravite;
    nouvelle->genre = genre;
    nouvelle->suivante = NULL;

    if (vehicule->victimes == NULL) {
        vehicule->victimes = nouvelle;
    } else {
        derniere = vehicule->victimes;
        while (derniere->suivante != NULL) {
            derniere = derniere->suivante;
        }
        derniere->suivante = nouvelle;
    }
}

// transforme le code du type d'usager en texte (1 conducteur, 2 passager, 3 pieton)
const char *texte_usager(int type_usager)
{
    switch (type_usager) {
    case 1: return "Conducteur";
    case 2: return "Passager";
    case 3: return "Piéton";
    default: return "Usager (type non renseigné)";
    }
}

// transforme le code du genre en texte (1 homme, 2 femme)
const char *texte_genre(int genre)
{
    switch (genre) {
    case 1: return "homme";
    case 2: return "femme";
    default: return "genre non renseigné";
    }
}

// transforme le code de gravité en texte (1 indemne, 2 tue, 3 blesse grave, 4 blesse leger)
const char *texte_gravite(int gravite)
{
    switch (gravite) {
    case 1: return "indemne";
    case 2: return "tué";
    case 3: return "blessé grave";
    case 4: return "blessé léger";
    default: return "gravité non renseignée";
    }
}

// transforme le code du trajet en texte (1 a 5 connus, 6 et plus = autre)
const char *texte_trajet(int trajet)
{
    switch (trajet) {
    case 1: return "domicile - travail";
    case 2: return "domicile - école";
    case 3: return "courses";
    case 4: return "déplacement professionnel";
    case 5: return "loisirs";
    default:
        if (trajet >= 6) {
            return "autre";
        }
        return "non renseigné";
    }
}
