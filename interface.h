#ifndef INTERFACE_H
#define INTERFACE_H
#include <gtk/gtk.h>
#include "parking.h"

/* Charge le thème graphique « Menthe douce » (appel multiple sans effet). */
void appliquer_style(void);

void afficher_interface(
    int argc,
    char *argv[],
    Parking *parking,
    Tarification tarifs
);
void ouvrir_page_dashboard(GtkWidget *widget, gpointer data);

#endif
