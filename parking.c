
#include "parking.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
void libererArbre(NoeudArbre *racine);

/* =================================
   GESTION DE LA LISTE CHAINEE
   ================================= */

/* Ajouter un vehicule dans la liste */
void ajouterVehiculeListe(Parking *p, Vehicule v) {
   NoeudListe *nouveau = malloc(sizeof(NoeudListe));

    if (nouveau == NULL) {
        printf("Erreur de memoire !\n");
        return;
    }

    nouveau->vehicule = v;
    nouveau->suivant = p->vehicules;
    p->vehicules = nouveau;
}

/* Rechercher un vehicule dans la liste */
int rechercherVehicule(Parking *p, const char *matricule,
                       Vehicule *sortie) {

    NoeudListe *courant = p->vehicules;

    while (courant != NULL) {

        if (strcmp(courant->vehicule.matricule,
                   matricule) == 0) {

            if (sortie != NULL) {
                *sortie = courant->vehicule;
            }

            return 1;
        }

        courant = courant->suivant;
    }

    return 0;
}

/* Supprimer un vehicule de la liste */
int supprimerVehiculeListe(Parking *p, const char *matricule,
                           Vehicule *sortie) {

    NoeudListe *courant = p->vehicules;
    NoeudListe *precedent = NULL;

    while (courant != NULL) {

        if (strcmp(courant->vehicule.matricule,
                   matricule) == 0) {

            if (sortie != NULL) {
                *sortie = courant->vehicule;
            }

            if (precedent == NULL) {
                p->vehicules = courant->suivant;
            } else {
                precedent->suivant = courant->suivant;
            }

            free(courant);
            return 1;
        }

        precedent = courant;
        courant = courant->suivant;
    }

    return 0;
}

/* =================================
   INITIALISATION DU PARKING
   ================================= */

void initialiserParking(Parking *p, int nbV, int nbM) {

    memset(p, 0, sizeof(Parking));
    p->historiqueAnnulation = NULL;
    p->nbVoitures = nbV;
    p->nbMotos = nbM;

    for (int i = 0; i < nbV; i++) {
        p->voitures[i].numero = i + 1;
        p->voitures[i].etat = LIBRE;
    }

    for (int i = 0; i < nbM; i++) {
        p->motos[i].numero = i + 1;
        p->motos[i].etat = LIBRE;
    }
}

/* =================================
   LIBERATION DE LA LISTE
   ================================= */

void libererParking(Parking *p) {

    NoeudListe *courant = p->vehicules;

    while (courant != NULL) {
        NoeudListe *temp = courant;
        courant = courant->suivant;
        free(temp);
    }

    p->vehicules = NULL;

    libererArbre(p->index);
    p->index = NULL;

    libererFile(&p->attenteVoitures.abonnes);
    libererFile(&p->attenteVoitures.ordinaires);

    libererFile(&p->attenteMotos.abonnes);
    libererFile(&p->attenteMotos.ordinaires);

    libererPile(p);
}
/* =================================
   GESTION DE L'ARBRE BINAIRE
   ================================= */

/* Inserer un matricule dans l'arbre */
NoeudArbre *insererArbre(NoeudArbre *racine,
                        const char *matricule) {

    if (racine == NULL) {

        NoeudArbre *nouveau = malloc(sizeof(NoeudArbre));

        if (nouveau == NULL) {
            printf("Erreur allocation memoire !\n");
            return NULL;
        }

        strcpy(nouveau->matricule, matricule);

        nouveau->gauche = NULL;
        nouveau->droite = NULL;

        return nouveau;
    }

    int comparaison = strcmp(matricule, racine->matricule);

    if (comparaison < 0) {
        racine->gauche =
            insererArbre(racine->gauche, matricule);
    }

    else if (comparaison > 0) {
        racine->droite =
            insererArbre(racine->droite, matricule);
    }

    return racine;
}

/* Rechercher un matricule dans l'arbre */
int rechercherArbre(NoeudArbre *racine,
                    const char *matricule) {

    if (racine == NULL) {
        return 0;
    }


    int comparaison = strcmp(matricule, racine->matricule);

    if (comparaison == 0) {
        return 1;
    }

    if (comparaison < 0) {
        return rechercherArbre(racine->gauche, matricule);
    }

    return rechercherArbre(racine->droite, matricule);
}

/* Afficher les matricules dans l'ordre alphabetique */ 
void afficherArbre(NoeudArbre *racine) {

    if (racine != NULL) {

        afficherArbre(racine->gauche);

        printf("%s\n", racine->matricule);

        afficherArbre(racine->droite);
    }
}

/* Liberer la memoire de l'arbre */
void libererArbre(NoeudArbre *racine) {

    if (racine != NULL) {

        libererArbre(racine->gauche);

        libererArbre(racine->droite);

        free(racine);
    }
}

/* =================================
   GESTION DES FILES D'ATTENTE
   ================================= */

/* Ajouter un vehicule a la fin de la file */
int enfiler(File *f, Vehicule v) {

    NoeudFile *nouveau = malloc(sizeof(NoeudFile));

    if (nouveau == NULL) {
        printf("Erreur allocation memoire !\n");
        return 0;
    }

    nouveau->vehicule = v;
    nouveau->suivant = NULL;

    if (f->fin == NULL) {
        f->tete = nouveau;
        f->fin = nouveau;
    } else {
        f->fin->suivant = nouveau;
        f->fin = nouveau;
    }

    return 1;
}

/* Retirer le premier vehicule de la file */
int defiler(File *f, Vehicule *v) {

    if (f->tete == NULL) {
        return 0;
    }

    NoeudFile *temp = f->tete;

    *v = temp->vehicule;

    f->tete = f->tete->suivant;

    if (f->tete == NULL) {
        f->fin = NULL;
    }

    free(temp);

    return 1;
}

/* Ajouter selon la priorite du client */
int ajouterFilePrioritaire(FilePriorite *fp, Vehicule v) {

    if (v.statut == ABONNE) {
        return enfiler(&fp->abonnes, v);
    }

    return enfiler(&fp->ordinaires, v);
}

/* Recuperer le prochain vehicule prioritaire */
int prochainVehicule(FilePriorite *fp, Vehicule *v) {

    if (defiler(&fp->abonnes, v)) {
        return 1;
    }

    if (defiler(&fp->ordinaires, v)) {
        return 1;
    }

    return 0;
}

/* Afficher une file */
void afficherUneFile(File *f) {

    NoeudFile *courant = f->tete;

    if (courant == NULL) {
        printf("File vide.\n");
        return;
    }

    while (courant != NULL) {

        printf("Matricule : %s\n",
               courant->vehicule.matricule);

        courant = courant->suivant;
    }
}

/* =================================
   GESTION DE LA PILE
   ================================= */

/* Ajouter une operation dans la pile */
int empilerOperation(Parking *p, Operation op) {

    NoeudPile *nouveau = malloc(sizeof(NoeudPile));

    if (nouveau == NULL) {
        printf("Erreur allocation memoire !\n");
        return 0;
    }

    nouveau->operation = op;

    /* Le nouveau noeud devient le sommet */
    nouveau->suivant = p->historiqueAnnulation;

    p->historiqueAnnulation = nouveau;

    return 1;
}

/* Retirer la derniere operation */
int depilerOperation(Parking *p, Operation *op) {

    if (p->historiqueAnnulation == NULL) {
        printf("La pile est vide.\n");
        return 0;
    }

    NoeudPile *temp = p->historiqueAnnulation;

    *op = temp->operation;

    p->historiqueAnnulation = temp->suivant;

    free(temp);

    return 1;
}
void libererFile(File *f) {
    Vehicule v;

    while (defiler(f, &v)) {
        /* Chaque noeud est libéré par defiler() */
    }
}
void libererPile(Parking *p) {
    Operation op;

    while (depilerOperation(p, &op)) {
        /* Chaque noeud est libéré par depilerOperation() */
    }
}

/* Afficher la derniere operation */
void afficherDerniereOperation(Parking *p) {

    if (p->historiqueAnnulation == NULL) {
        printf("Aucune operation enregistree.\n");
        return;
    }

    Operation op = p->historiqueAnnulation->operation;

    printf("\nDerniere operation : ");

    if (op.typeOperation == 1) {
        printf("Entree du vehicule\n");
    }
    else if (op.typeOperation == 2) {
        printf("Sortie du vehicule\n");
    }

    printf("Matricule : %s\n",
           op.vehicule.matricule);
}

/* =================================
   TARIFICATION DYNAMIQUE
   ================================= */

/*
   Les tarifs sont exprimes en millimes par minute.
   Exemple : 10 signifie 10 millimes par minute.
*/

long calculerPrix(Vehicule v, time_t sortie,
                  Tarification t, long *minutes) {

    /* Calculer la duree en secondes */
    double duree = difftime(sortie, v.heureEntree);

    if (duree < 0) {
        duree = 0;
    }

    /* Arrondir au nombre de minutes superieur */
    long dureeMinutes = (long)(duree / 60);

    if (duree > dureeMinutes * 60) {
        dureeMinutes++;
    }

    if (minutes != NULL) {
        *minutes = dureeMinutes;
    }

    long prixTotal = 0;

    /* Examiner chaque minute de stationnement */
    for (long i = 0; i < dureeMinutes; i++) {

        time_t instant = v.heureEntree + i * 60;
        struct tm *heure = localtime(&instant);

        if (heure == NULL) {
            continue;
        }

        int h = heure->tm_hour;

        int estPointe;

        if (t.peakDebut < t.peakFin) {
            estPointe = (h >= t.peakDebut &&
                         h < t.peakFin);
        } else {
            /* Cas ou la pointe traverse minuit */
            estPointe = (h >= t.peakDebut ||
                         h < t.peakFin);
        }

        long tarif;

        if (v.type == VOITURE) {
            tarif = estPointe
                    ? t.tarifPeakVoiture
                    : t.tarifNormalVoiture;
        } else {
            tarif = estPointe
                    ? t.tarifPeakMoto
                    : t.tarifNormalMoto;
        }

        prixTotal += tarif;
    }

    return prixTotal;
}
void formaterDuree(long minutes, char *texte, size_t taille) {

    long heures = minutes / 60;
    long minutesRestantes = minutes % 60;

    if (heures > 0) {
        snprintf(texte, taille, "%ld h %02ld min",
                 heures, minutesRestantes);
    } else {
        snprintf(texte, taille, "%ld min", minutesRestantes);
    }
}

/* =================================
   SAUVEGARDE DES DONNEES
   ================================= */

void sauvegarder(Parking *p) {

    FILE *fichier = fopen("data/parking.txt", "w");

    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier.\n");
        return;
    }

    NoeudListe *courant = p->vehicules;

    while (courant != NULL) {

        Vehicule v = courant->vehicule;

        fprintf(fichier, "%s %d %d %lld %d\n",
                v.matricule,
                v.type,
                v.statut,
                (long long)v.heureEntree,
                v.numeroPlace);

        courant = courant->suivant;
    }

    fclose(fichier);

    printf("Sauvegarde effectuee avec succes !\n");
}


/* =================================
   CHARGEMENT DES DONNEES
   ================================= */

void charger(Parking *p) {

    FILE *fichier = fopen("data/parking.txt", "r");

    if (fichier == NULL) {
        printf("Aucune sauvegarde trouvee.\n");
        return;
    }

    char matricule[MATRICULE_LEN];
    int type, statut, numeroPlace;
    long long heureEntree;

    while (fscanf(fichier, "%19s %d %d %lld %d",
                  matricule,
                  &type,
                  &statut,
                  &heureEntree,
                  &numeroPlace) == 5) {

        Vehicule v;

        strcpy(v.matricule, matricule);
        v.type = (TypeVehicule)type;
        v.statut = (StatutClient)statut;
        v.heureEntree = (time_t)heureEntree;
        v.numeroPlace = numeroPlace;

        /* Verifier les informations */
        if (type != VOITURE && type != MOTO) {
            continue;
        }

        if (statut != ORDINAIRE && statut != ABONNE) {
            continue;
        }

        /* Restaurer une voiture */
        if (v.type == VOITURE) {

            if (numeroPlace < 1 ||
                numeroPlace > p->nbVoitures) {
                continue;
            }

            if (p->voitures[numeroPlace - 1].etat == OCCUPEE) {
                continue;
            }

            p->voitures[numeroPlace - 1].etat = OCCUPEE;

            strcpy(p->voitures[numeroPlace - 1].matricule,
                   matricule);
        }

        /* Restaurer une moto */
        else {

            if (numeroPlace < 1 ||
                numeroPlace > p->nbMotos) {
                continue;
            }

            if (p->motos[numeroPlace - 1].etat == OCCUPEE) {
                continue;
            }

            p->motos[numeroPlace - 1].etat = OCCUPEE;

            strcpy(p->motos[numeroPlace - 1].matricule,
                   matricule);
        }

        ajouterVehiculeListe(p, v);
        p->index = insererArbre(p->index, matricule);
    }

    fclose(fichier);

    printf("Chargement termine !\n");
}

/* =================================
   AFFICHAGE DU PLAN DU PARKING
   ================================= */

void afficherPlan(const Parking *p) {

    printf("\n========== PARKING VOITURES ==========\n");

    for (int i = 0; i < p->nbVoitures; i++) {

        printf("Place %d : ", p->voitures[i].numero);

        if (p->voitures[i].etat == LIBRE) {
            printf("[ LIBRE ]\n");
        } else {
            printf("[ OCCUPEE ] Matricule : %s\n",
                   p->voitures[i].matricule);
        }
    }

    printf("\n========== PARKING MOTOS =============\n");

    for (int i = 0; i < p->nbMotos; i++) {

        printf("Place %d : ", p->motos[i].numero);

        if (p->motos[i].etat == LIBRE) {
            printf("[ LIBRE ]\n");
        } else {
            printf("[ OCCUPEE ] Matricule : %s\n",
                   p->motos[i].matricule);
        }
    }
}

/* =================================
   ENTREE D'UN VEHICULE
   ================================= */

/* Chercher une place libre pour une voiture */
int trouverPlaceVoiture(Parking *p) {

    for (int i = 0; i < p->nbVoitures; i++) {

        if (p->voitures[i].etat == LIBRE) {
            return i;
        }
    }

    return -1;
}

/* Chercher une place libre pour une moto */
int trouverPlaceMoto(Parking *p) {

    for (int i = 0; i < p->nbMotos; i++) {

        if (p->motos[i].etat == LIBRE) {
            return i;
        }
    }

    return -1;
}

/* Enregistrer l'entree d'un vehicule */
int entrerVehicule(Parking *p, Vehicule v) {

    /* Verifier si le matricule existe deja */
    if (rechercherVehicule(p, v.matricule, NULL)) {
        printf("Ce vehicule est deja dans le parking !\n");
        return 0;
    }

    int place = -1;

    /* Chercher une place selon le type */
    if (v.type == VOITURE) {
        place = trouverPlaceVoiture(p);
    }
    else if (v.type == MOTO) {
        place = trouverPlaceMoto(p);
    }
    else {
        printf("Type de vehicule invalide !\n");
        return 0;
    }

    /* Si aucune place n'est disponible */
    if (place == -1) {

        if (v.type == VOITURE) {
            if (!ajouterFilePrioritaire(
                    &p->attenteVoitures, v)) {
                return 0;
            }
        }
        else {
            if (!ajouterFilePrioritaire(
                    &p->attenteMotos, v)) {
                return 0;
            }
        }

        printf("Parking complet pour ce type de vehicule.\n");
        printf("Vehicule ajoute a la file d'attente.\n");

        return 2;
    }

    /* Enregistrer l'heure d'entree */
    v.heureEntree = time(NULL);

    /* Attribuer la place */
    if (v.type == VOITURE) {
        p->voitures[place].etat = OCCUPEE;

        strcpy(p->voitures[place].matricule,
               v.matricule);
    }
    else {
        p->motos[place].etat = OCCUPEE;

        strcpy(p->motos[place].matricule,
               v.matricule);
    }

    v.numeroPlace = place + 1;

    /* Ajouter le vehicule a la liste chainee */
    ajouterVehiculeListe(p, v);

    /* Ajouter son matricule dans l'arbre */
    p->index = insererArbre(p->index, v.matricule);

    /* Enregistrer l'operation dans la pile */
    Operation op;
    op.typeOperation = 1;
    op.vehicule = v;

    empilerOperation(p, op);

    printf("Entree effectuee avec succes !\n");
    printf("Place attribuee : %d\n", v.numeroPlace);

    return 1;
}

/* =================================
   SORTIE D'UN VEHICULE
   ================================= */

/* Supprimer un matricule de l'arbre */
NoeudArbre *supprimerArbre(NoeudArbre *racine,
                           const char *matricule) {

    if (racine == NULL) {
        return NULL;
    }

    int comparaison = strcmp(matricule, racine->matricule);

    if (comparaison < 0) {
        racine->gauche = supprimerArbre(
            racine->gauche, matricule);
    }
    else if (comparaison > 0) {
        racine->droite = supprimerArbre(
            racine->droite, matricule);
    }
    else {

        if (racine->gauche == NULL) {
            NoeudArbre *temp = racine->droite;
            free(racine);
            return temp;
        }

        if (racine->droite == NULL) {
            NoeudArbre *temp = racine->gauche;
            free(racine);
            return temp;
        }

        NoeudArbre *successeur = racine->droite;

        while (successeur->gauche != NULL) {
            successeur = successeur->gauche;
        }

        strcpy(racine->matricule, successeur->matricule);

        racine->droite = supprimerArbre(
            racine->droite, successeur->matricule);
    }

    return racine;
}


/* Sortir un vehicule du parking */
int sortirVehicule(Parking *p, const char *matricule,
                   Tarification t) {

    Vehicule v;

    /* Rechercher le vehicule */
    if (!rechercherVehicule(p, matricule, &v)) {
        printf("Vehicule introuvable !\n");
        return 0;
    }

    /* Calculer le prix */
    time_t heureSortie = time(NULL);
    long minutes = 0;

    long prix = calculerPrix(
        v, heureSortie, t, &minutes);

    /* Enregistrer l'operation dans la pile */
    Operation op;
    op.typeOperation = 2;
    op.vehicule = v;

    empilerOperation(p, op);

    /* Liberer la place */
    if (v.type == VOITURE) {
        p->voitures[v.numeroPlace - 1].etat = LIBRE;

        p->voitures[v.numeroPlace - 1].matricule[0] = '\0';
    }
    else {
        p->motos[v.numeroPlace - 1].etat = LIBRE;

        p->motos[v.numeroPlace - 1].matricule[0] = '\0';
    }

    /* Supprimer le vehicule de la liste */
    supprimerVehiculeListe(p, matricule, NULL);

    /* Supprimer le matricule de l'arbre */
    p->index = supprimerArbre(p->index, matricule);

    /* Afficher le resultat */
    printf("\n===== SORTIE DU VEHICULE =====\n");
    printf("Matricule : %s\n", matricule);
    char dureeFormatee[50];

    formaterDuree(minutes, dureeFormatee, sizeof(dureeFormatee));

    printf("Duree : %s\n", dureeFormatee);
    printf("Montant a payer : %ld millimes\n", prix);
    printf("Place liberee avec succes !\n");
    traiterAttente(p, v.type);

    return 1;
}

/* =================================
   TRAITEMENT DE LA FILE D'ATTENTE
   ================================= */

void traiterAttente(Parking *p, TypeVehicule type) {

    int place = -1;

    if (type == VOITURE) {
        place = trouverPlaceVoiture(p);
    }
    else if (type == MOTO) {
        place = trouverPlaceMoto(p);
    }

    if (place == -1) {
        return;
    }

    FilePriorite *file;

    if (type == VOITURE) {
        file = &p->attenteVoitures;
    }
    else {
        file = &p->attenteMotos;
    }

    Vehicule v;

    if (!prochainVehicule(file, &v)) {
        return;
    }

    v.heureEntree = time(NULL);
    v.numeroPlace = place + 1;

    if (type == VOITURE) {
        p->voitures[place].etat = OCCUPEE;
        strcpy(p->voitures[place].matricule, v.matricule);
    }
    else {
        p->motos[place].etat = OCCUPEE;
        strcpy(p->motos[place].matricule, v.matricule);
    }

    ajouterVehiculeListe(p, v);
    p->index = insererArbre(p->index, v.matricule);

    Operation op;
    op.typeOperation = 1;
    op.vehicule = v;
    empilerOperation(p, op);

    printf("\nLe vehicule %s quitte la file d'attente.\n",
           v.matricule);
    printf("Nouvelle place attribuee : %d\n", v.numeroPlace);
}
void annulerDerniereOperation(Parking *p) {

    Operation op;

    /* Recuperer la derniere operation */
    if (!depilerOperation(p, &op)) {
        printf("\nAucune operation a annuler.\n");
        return;
    }

    Vehicule v = op.vehicule;
    int index = v.numeroPlace - 1;

    /* ANNULER UNE ENTREE */
    if (op.typeOperation == 1) {

        if (v.type == VOITURE &&
            index >= 0 && index < p->nbVoitures) {

            p->voitures[index].etat = LIBRE;
            p->voitures[index].matricule[0] = '\0';

        } else if (v.type == MOTO &&
                   index >= 0 && index < p->nbMotos) {

            p->motos[index].etat = LIBRE;
            p->motos[index].matricule[0] = '\0';

        } else {
            printf("Erreur : place invalide.\n");
            empilerOperation(p, op);
            return;
        }

        supprimerVehiculeListe(p, v.matricule, NULL);
        p->index = supprimerArbre(p->index, v.matricule);

        printf("\nEntree du vehicule %s annulee.\n", v.matricule);
    }

    /* ANNULER UNE SORTIE */
    else if (op.typeOperation == 2) {

        int placeLibre = 0;

        if (v.type == VOITURE &&
            index >= 0 && index < p->nbVoitures &&
            p->voitures[index].etat == LIBRE) {

            p->voitures[index].etat = OCCUPEE;
            strcpy(p->voitures[index].matricule, v.matricule);
            placeLibre = 1;

        } else if (v.type == MOTO &&
                   index >= 0 && index < p->nbMotos &&
                   p->motos[index].etat == LIBRE) {

            p->motos[index].etat = OCCUPEE;
            strcpy(p->motos[index].matricule, v.matricule);
            placeLibre = 1;
        }

        if (!placeLibre) {
            printf("Impossible d'annuler : ancienne place non libre.\n");
            empilerOperation(p, op);
            return;
        }

        ajouterVehiculeListe(p, v);
        p->index = insererArbre(p->index, v.matricule);

        printf("\nSortie du vehicule %s annulee.\n", v.matricule);
        printf("Le vehicule a retrouve sa place %d.\n", v.numeroPlace);
    }

    else {
        printf("Type d'operation inconnu.\n");
        empilerOperation(p, op);
    }
}
void afficherStatistiques(Parking *p) {

    int voituresOccupees = 0;
    int motosOccupees = 0;

    for (int i = 0; i < p->nbVoitures; i++) {
        if (p->voitures[i].etat == OCCUPEE) {
            voituresOccupees++;
        }
    }

    for (int i = 0; i < p->nbMotos; i++) {
        if (p->motos[i].etat == OCCUPEE) {
            motosOccupees++;
        }
    }

    int totalPlaces = p->nbVoitures + p->nbMotos;
    int placesOccupees = voituresOccupees + motosOccupees;
    int placesLibres = totalPlaces - placesOccupees;
    int voituresEnAttente =
        compterFile(&p->attenteVoitures.abonnes) +
        compterFile(&p->attenteVoitures.ordinaires);

    int motosEnAttente =
        compterFile(&p->attenteMotos.abonnes) +
        compterFile(&p->attenteMotos.ordinaires);

    int totalEnAttente = voituresEnAttente + motosEnAttente;

    float tauxOccupation = 0;

    if (totalPlaces > 0) {
        tauxOccupation = (float)placesOccupees / totalPlaces * 100;
    }


    printf("\n========== STATISTIQUES PARKEASE ==========\n");

    printf("Nombre total de places : %d\n", totalPlaces);
    printf("Places occupees        : %d\n", placesOccupees);
    printf("Places libres          : %d\n", placesLibres);

    printf("Voitures presentes     : %d\n", voituresOccupees);
    printf("Motos presentes        : %d\n", motosOccupees);

    printf("===========================================\n");
    printf("Voitures en attente    : %d\n", voituresEnAttente);
    printf("Motos en attente       : %d\n", motosEnAttente);
    printf("Total en attente       : %d\n", totalEnAttente);

    printf("Taux d'occupation      : %.2f%%\n", tauxOccupation);
}
int compterFile(File *f) {
    int compteur = 0;
    NoeudFile *courant = f->tete;

    while (courant != NULL) {
        compteur++;
        courant = courant->suivant;
    }

    return compteur;
}
 

