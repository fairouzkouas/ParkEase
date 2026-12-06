# ParkEase — Gestion intelligente d'un parking

## 1. Présentation du projet

ParkEase est une application développée en langage C avec une interface graphique GTK. Elle permet de gérer un parking intelligent à capacité limitée.

L'application facilite la gestion des véhicules, des places de stationnement, des entrées et sorties ainsi que des véhicules en attente.

## 2. Fonctionnalités principales

- **Gestion des véhicules :** enregistrer et rechercher les véhicules.
- **Gestion des entrées et sorties :** enregistrer l'arrivée et le départ des véhicules.
- **Gestion des places :** affecter, libérer et consulter les places disponibles.
- **Gestion de la file d'attente :** gérer les véhicules lorsque le parking est complet.
- **Statistiques :** consulter les informations sur l'occupation du parking.

## 3. Fonctionnalités complémentaires

- **Tarification intelligente :** calculer automatiquement le prix selon le type de véhicule et les heures de stationnement, avec une tarification adaptée aux heures de pointe.
- **Historique et annulation :** conserver les dernières opérations et permettre l'annulation de la dernière opération effectuée.

## 4. Technologies utilisées

- Langage de programmation : C
- Interface graphique : GTK 3
- Compilateur : GCC
- Environnement de développement : MSYS2 UCRT64

## 5. Organisation des fichiers

```text
ParkEase/
│
├── main.c
├── parking.c
├── parking.h
├── structures.h
├── interface.c
├── interface.h
└── README.md
```

## 6. Compilation et exécution

### Prérequis
- GCC
- GTK 3
- MSYS2 avec l'environnement UCRT64

### Commande de compilation

```bash
gcc -Wall main.c parking.c interface.c -o ParkEase.exe $(pkg-config --cflags --libs gtk+-3.0)
```

### Exécution

```bash
./ParkEase.exe
```

## 7. Objectif du projet

L'objectif de ParkEase est de proposer une solution simple et efficace pour améliorer la gestion d'un parking, optimiser l'utilisation des places et faciliter le suivi des opérations.

## 8. Auteurs

Projet réalisé dans le cadre d'un travail universitaire en programmation C.
