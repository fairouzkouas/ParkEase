
#ifndef PARKING_H
#define PARKING_H
#include <stddef.h>

#include "structures.h"

/* Initialisation et liberation */
void libererParking(Parking *p);
void libererFile(File *f);
void libererPile(Parking *p);
void initialiserParking(Parking *p, int nbV, int nbM);
void formaterDuree(long minutes, char *texte, size_t taille);


/* Gestion des vehicules */
int entrerVehicule(Parking *p, Vehicule v);
int sortirVehicule(Parking *p, const char *matricule, Tarification t);
int rechercherVehicule(Parking *p, const char *matricule,
                       Vehicule *sortie);

/* Affichage */
void afficherPlan(const Parking *p);
void afficherTableauBord(const Parking *p);
void afficherVehicules(const Parking *p);
void afficherFiles(const Parking *p);
void afficherStatistiques(Parking *p);

/* File d'attente et annulation */
void traiterAttente(Parking *p, TypeVehicule type);
void annulerDerniereOperation(Parking *p);
int empilerOperation(Parking *p, Operation op);
int depilerOperation(Parking *p, Operation *op);
void afficherDerniereOperation(Parking *p);

/* Tarification */
long calculerPrix(Vehicule v, time_t sortie,
                  Tarification t, long *minutes);

/* Sauvegarde et chargement */
void sauvegarder(Parking *p);
void charger(Parking *p);

/* Places disponibles */
int trouverPlaceVoiture(Parking *p);
int trouverPlaceMoto(Parking *p);

/* File d'attente */
int compterFile(File *f);

#endif
