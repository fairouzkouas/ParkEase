#include <gtk/gtk.h>
#include <glib.h>
#include <stdio.h>
#include "parking.h"
#include "interface.h"

/* Fenetre de configuration : tout se fait graphiquement, sans saisie CMD. */
static int choisir_capacites(int *nbVoitures, int *nbMotos)
{
    appliquer_style();

    GtkWidget *dialog = gtk_dialog_new_with_buttons(
        "Bienvenue dans ParkEase",
        NULL,
        GTK_DIALOG_MODAL,
        "Quitter", GTK_RESPONSE_CANCEL,
        "Démarrer", GTK_RESPONSE_ACCEPT,
        NULL);

    GtkWidget *boutonDemarrer = gtk_dialog_get_widget_for_response(
        GTK_DIALOG(dialog), GTK_RESPONSE_ACCEPT);
    if (boutonDemarrer != NULL)
        gtk_style_context_add_class(
            gtk_widget_get_style_context(boutonDemarrer), "suggested-action");
    gtk_dialog_set_default_response(GTK_DIALOG(dialog), GTK_RESPONSE_ACCEPT);

    gtk_window_set_default_size(GTK_WINDOW(dialog), 520, -1);
    gtk_window_set_position(GTK_WINDOW(dialog), GTK_WIN_POS_CENTER);

    GtkWidget *contenu = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    GtkWidget *boite = gtk_box_new(GTK_ORIENTATION_VERTICAL, 18);
    gtk_container_set_border_width(GTK_CONTAINER(boite), 26);

    /* En-tete : pastille + titre */
    GtkWidget *entete = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 14);
    GtkWidget *colonne = gtk_box_new(GTK_ORIENTATION_VERTICAL, 3);
    GtkWidget *pastille = gtk_label_new("🅿️");
    GtkStyleContext *ctx = gtk_widget_get_style_context(pastille);
    gtk_style_context_add_class(ctx, "chip");
    gtk_style_context_add_class(ctx, "chip-grand");
    gtk_style_context_add_class(ctx, "chip-3");
    gtk_widget_set_valign(pastille, GTK_ALIGN_CENTER);

    GtkWidget *titre = gtk_label_new("Configurez votre parking");
    gtk_widget_set_halign(titre, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(titre), "config-title");

    GtkWidget *description = gtk_label_new(
        "Indiquez le nombre de places pour commencer.");
    gtk_widget_set_halign(description, GTK_ALIGN_START);
    gtk_label_set_xalign(GTK_LABEL(description), 0.0);
    gtk_label_set_line_wrap(GTK_LABEL(description), TRUE);
    gtk_style_context_add_class(gtk_widget_get_style_context(description), "config-desc");

    gtk_box_pack_start(GTK_BOX(colonne), titre, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(colonne), description, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(entete), pastille, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(entete), colonne, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(boite), entete, FALSE, FALSE, 0);

    /* Champs */
    GtkWidget *grille = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grille), 8);
    gtk_grid_set_column_spacing(GTK_GRID(grille), 16);
    gtk_grid_set_column_homogeneous(GTK_GRID(grille), TRUE);

    GtkWidget *spinVoitures = gtk_spin_button_new_with_range(0, MAX_PLACES, 1);
    GtkWidget *spinMotos = gtk_spin_button_new_with_range(0, MAX_PLACES, 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinVoitures), 200);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinMotos), 0);
    gtk_entry_set_activates_default(GTK_ENTRY(spinVoitures), TRUE);
    gtk_entry_set_activates_default(GTK_ENTRY(spinMotos), TRUE);

    GtkWidget *labelV = gtk_label_new("🚗  PLACES VOITURES");
    GtkWidget *labelM = gtk_label_new("🏍️  PLACES MOTOS");
    gtk_widget_set_halign(labelV, GTK_ALIGN_START);
    gtk_widget_set_halign(labelM, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(labelV), "champ-label");
    gtk_style_context_add_class(gtk_widget_get_style_context(labelM), "champ-label");

    gtk_grid_attach(GTK_GRID(grille), labelV, 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grille), labelM, 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grille), spinVoitures, 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grille), spinMotos, 1, 1, 1, 1);
    gtk_box_pack_start(GTK_BOX(boite), grille, FALSE, FALSE, 0);

    char texteMax[80];
    snprintf(texteMax, sizeof(texteMax),
             "Capacité totale maximale : %d places.", MAX_PLACES);
    GtkWidget *info = gtk_label_new(texteMax);
    gtk_widget_set_halign(info, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(info), "config-desc");
    gtk_box_pack_start(GTK_BOX(boite), info, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(contenu), boite, TRUE, TRUE, 0);

    gtk_widget_show_all(dialog);
    int reponse = gtk_dialog_run(GTK_DIALOG(dialog));
    if (reponse == GTK_RESPONSE_ACCEPT)
    {
        *nbVoitures = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinVoitures));
        *nbMotos = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinMotos));
    }
    gtk_widget_destroy(dialog);

    if (reponse != GTK_RESPONSE_ACCEPT)
        return 0;
    if (*nbVoitures + *nbMotos <= 0 || *nbVoitures + *nbMotos > MAX_PLACES)
    {
        GtkWidget *erreur = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                                                   GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
                                                   "La capacité totale doit être comprise entre 1 et %d places.", MAX_PLACES);
        gtk_dialog_run(GTK_DIALOG(erreur));
        gtk_widget_destroy(erreur);
        return choisir_capacites(nbVoitures, nbMotos);
    }
    return 1;
}

/* Sauvegarder les capacites du parking */
static void sauvegarder_capacites(int nbVoitures, int nbMotos)
{
    FILE *f = fopen("data/config.txt", "w");

    if (f == NULL)
    {
        printf("Erreur sauvegarde capacites.\n");
        return;
    }

    fprintf(f, "%d %d\n", nbVoitures, nbMotos);
    fclose(f);
}

/* Charger les capacites sauvegardees */
static int charger_capacites(int *nbVoitures, int *nbMotos)
{
    FILE *f = fopen("data/config.txt", "r");

    if (f == NULL)
        return 0;

    int resultat = fscanf(f, "%d %d", nbVoitures, nbMotos);
    fclose(f);

    if (resultat != 2 ||
        *nbVoitures < 0 ||
        *nbMotos < 0 ||
        *nbVoitures + *nbMotos <= 0 ||
        *nbVoitures + *nbMotos > MAX_PLACES)
    {
        return 0;
    }

    return 1;
}

int main(int argc, char *argv[])
{
    gtk_init(&argc, &argv);

    /* Creer le dossier des donnees */
    g_mkdir_with_parents("data", 0755);

    int nbVoitures = 0;
    int nbMotos = 0;

    /* Demander les capacites a chaque lancement */
    if (!choisir_capacites(&nbVoitures, &nbMotos))
        return 0;

    Parking parking;
    Tarification tarifs;

    initialiserParking(&parking, nbVoitures, nbMotos);

    tarifs.tarifNormalVoiture = 10;
    tarifs.tarifPeakVoiture = 15;
    tarifs.tarifNormalMoto = 5;
    tarifs.tarifPeakMoto = 8;
    tarifs.peakDebut = 8;
    tarifs.peakFin = 10;

    /* Charger les vehicules */
    charger(&parking);

    /* Afficher l'interface */
    afficher_interface(argc, argv, &parking, tarifs);

    /* Sauvegarder avant de quitter */
    sauvegarder(&parking);

    libererParking(&parking);

    return 0;
}
