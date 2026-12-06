
#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <time.h>

#define MAX_PLACES 200
#define MATRICULE_LEN 20

/* Types de vehicules */
typedef enum {
    VOITURE = 1,
    MOTO = 2
} TypeVehicule;

/* Statut de la place */
typedef enum {
    LIBRE = 0,
    OCCUPEE = 1
} EtatPlace;

/* Statut du client */
typedef enum {
    ORDINAIRE = 0,
    ABONNE = 1
} StatutClient;

/* Structure Vehicule */
typedef struct {
    char matricule[MATRICULE_LEN];
    TypeVehicule type;
    StatutClient statut;
    time_t heureEntree;
    int numeroPlace;
} Vehicule;

/* Structure Place */
typedef struct {
    int numero;
    EtatPlace etat;
    char matricule[MATRICULE_LEN];
} Place;

/* Liste chainee des vehicules */
typedef struct NoeudListe {
    Vehicule vehicule;
    struct NoeudListe *suivant;
} NoeudListe;

/* Arbre binaire de recherche */
typedef struct NoeudArbre {
    char matricule[MATRICULE_LEN];
    struct NoeudArbre *gauche;
    struct NoeudArbre *droite;
} NoeudArbre;

/* Noeud d'une file d'attente */
typedef struct NoeudFile {
    Vehicule vehicule;
    struct NoeudFile *suivant;
} NoeudFile;

/* File FIFO */
typedef struct {
    NoeudFile *tete;
    NoeudFile *fin;
} File;

/* File avec priorite */
typedef struct {
    File abonnes;
    File ordinaires;
} FilePriorite;

/* Operation pour la pile */
typedef struct {
    int typeOperation;
    Vehicule vehicule;
} Operation;

typedef struct NoeudPile {
    Operation operation;
    struct NoeudPile *suivant;
} NoeudPile;

/* Structure principale du parking */
typedef struct {
    Place voitures[MAX_PLACES];
    Place motos[MAX_PLACES];

    int nbVoitures;
    int nbMotos;

    NoeudListe *vehicules;
    NoeudArbre *index;

    FilePriorite attenteVoitures;
    FilePriorite attenteMotos;

    NoeudPile *historiqueAnnulation;
} Parking;

/* Structure de tarification */
typedef struct {
    long tarifNormalVoiture;
    long tarifPeakVoiture;
    long tarifNormalMoto;
    long tarifPeakMoto;

    int peakDebut;
    int peakFin;
} Tarification;
#endif
