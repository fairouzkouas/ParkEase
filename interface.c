/*
 * ParkEase - interface GTK 3, thème « Menthe douce ».
 * Mêmes pages, mêmes fonctions de gestion : seule la présentation change.
 *
 * Animations :
 *  - apparition des pages (fondu + glissement vers le haut)
 *  - compteurs qui montent jusqu'à leur valeur
 *  - barres d'occupation qui se remplissent progressivement
 *  - survol des menus, boutons et cartes (transitions CSS)
 */
#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "interface.h"

/* ------------------------------------------------------------------ */
/*  Variables globales (inchangées)                                     */
/* ------------------------------------------------------------------ */
GtkWidget *zoneCentrale;
GtkWidget *champMatriculeSortie;
GtkWidget *labelTotalPlaces;
GtkWidget *labelVoitures;
GtkWidget *labelDisponibles;
GtkWidget *labelAttente;
Parking *parkingActuel;
Tarification tarifsActuels;
GtkWidget *champMatricule;
GtkWidget *choixType;
GtkWidget *choixStatut;

/* Nouvelles variables d'interface */
static GtkWidget *barreOccupation;
static GtkWidget *labelTaux;
static GtkWidget *fenetrePrincipale;
static GtkWidget *boutonsMenu[7];
static int pageCourante = 0;
static guint idTransition = 0;

enum
{
    PAGE_ACCUEIL = 0,
    PAGE_VEHICULES,
    PAGE_ENTREE,
    PAGE_PLACES,
    PAGE_ATTENTE,
    PAGE_STATISTIQUES,
    PAGE_SORTIE
};

/* Prototypes */
void ouvrir_page_statistiques(GtkWidget *bouton, gpointer donnees);
void ouvrir_page_attente(GtkWidget *bouton, gpointer donnees);
void ouvrir_page_vehicules(GtkWidget *bouton, gpointer donnees);
void ouvrir_page_places(GtkWidget *bouton, gpointer donnees);
void afficher_page_statistiques(GtkWidget *zone);
void afficher_page_attente(GtkWidget *zone);
void afficher_liste_vehicules(GtkWidget *zone);
void afficher_liste_places(GtkWidget *zone);
void afficher_file_gtk(GtkWidget *zone, File *file, const char *titre);
void vider_zone_centrale(void);
void actualiser_statistiques(Parking *parking);
int compter_places_occupees(Place places[], int nombre);
GtkWidget *creer_carte(const char *titre, const char *valeur,
                       GtkWidget **labelValeur);
void ouvrir_formulaire_entree(GtkWidget *bouton, gpointer donnees);
void ouvrir_formulaire_sortie(GtkWidget *bouton, gpointer donnees);

static void afficher_page(int index, gboolean animer);
static void afficher_accueil(GtkWidget *zone, GtkWidget *fenetre);
static void ouvrir_page_entree(GtkWidget *bouton, gpointer donnees);
static void ouvrir_page_sortie(GtkWidget *bouton, gpointer donnees);

/* ------------------------------------------------------------------ */
/*  Style « Menthe douce »                                              */
/* ------------------------------------------------------------------ */
void appliquer_style(void)
{
    static gboolean deja_applique = FALSE;
    if (deja_applique)
        return;
    deja_applique = TRUE;

    GtkCssProvider *css = gtk_css_provider_new();

    const gchar *style =
        /* Base */
        "window, dialog, messagedialog, messagedialog.background { background-color: #F4FBF8; }"
        "label { color: #1F3D33; font-family: 'Segoe UI', 'Noto Sans', Sans; }"
        "scrolledwindow { background-color: #F4FBF8; }"
        "scrollbar slider { background-color: #9ED6BF; border-radius: 8px; min-width: 8px; min-height: 8px; }"
        "scrollbar slider:hover { background-color: #5FBF9F; }"
        "scrollbar { background-color: transparent; }"

        /* Barre laterale */
        ".sidebar { background-color: #DDF3EA; border-right: 1px solid #C4E4D6; padding: 24px 14px; }"
        ".logo-titre { color: #1F3D33; font-size: 24px; font-weight: 800; }"
        ".logo-sous { color: #52776A; font-size: 11px; font-weight: 600; }"
        ".sidebar-caption { color: #52776A; font-size: 11px; font-weight: bold; letter-spacing: 1.4px; padding: 6px 10px; }"
        ".menu-item { background-image: none; background-color: transparent; border: 1px solid transparent;"
        " border-radius: 14px; box-shadow: none; padding: 9px 11px;"
        " transition: background-color 220ms ease, border-color 220ms ease, box-shadow 220ms ease; }"
        ".menu-item label { color: #1F3D33; font-size: 14px; font-weight: 600; }"
        ".menu-item:hover { background-image: none; background-color: #EEF9F4; border-color: #BFE0D2; }"
        ".menu-actif, .menu-actif:hover { background-image: none; background-color: #FFFFFF; border-color: #BFE0D2;"
        " box-shadow: 0 4px 12px rgba(35,132,106,0.16); }"
        ".menu-actif label { color: #1C6E58; font-weight: 800; }"
        ".menu-item:active { background-color: #CFEBDD; }"
        ".menu-item:focus { border-color: #23846A; }"
        ".menu-sortie { background-image: none; background-color: #23846A; border-color: #23846A; }"
        ".menu-sortie label { color: #FFFFFF; font-weight: 700; }"
        ".menu-sortie:hover { background-image: none; background-color: #1C6E58; border-color: #1C6E58; }"

        /* Pastilles d'icones */
        ".chip { border-radius: 11px; min-width: 34px; min-height: 34px; font-size: 17px; }"
        ".chip-grand { border-radius: 16px; min-width: 52px; min-height: 52px; font-size: 26px; }"
        ".chip-1 { background-color: #FFD98E; } .chip-2 { background-color: #A9D0F5; }"
        ".chip-3 { background-color: #8FD9B6; } .chip-4 { background-color: #C9B6F2; }"
        ".chip-5 { background-color: #FFC2A1; } .chip-6 { background-color: #F6B3D0; }"

        /* Zone centrale */
        ".zone-centrale { background-color: #F4FBF8; padding: 28px 34px; }"
        ".page-title { color: #1F3D33; font-size: 27px; font-weight: 800; }"
        ".page-subtitle { color: #4A6A5E; font-size: 14px; font-weight: 500; }"
        ".section-title, .section-heading { color: #1F3D33; font-size: 17px; font-weight: 800; }"

        /* Cartes */
        ".carte, .content-card { background-color: #FFFFFF; border: 1px solid #CDE9DD; border-radius: 20px;"
        " padding: 18px 20px; box-shadow: 0 8px 20px rgba(80,160,130,0.10);"
        " transition: box-shadow 250ms ease, border-color 250ms ease; }"
        ".carte:hover, .content-card:hover { box-shadow: 0 12px 28px rgba(80,160,130,0.22); border-color: #9ED6BF; }"
        ".carte-titre { color: #52776A; font-size: 11px; font-weight: 700; letter-spacing: 1px; }"
        ".carte-valeur { color: #1F3D33; font-size: 34px; font-weight: 800; }"
        ".taux-valeur { color: #23846A; font-size: 20px; font-weight: 800; }"

        /* Barres de progression */
        "progressbar trough { background-color: #E1F2EA; border: none; border-radius: 8px; min-height: 14px; }"
        "progressbar progress { background-image: linear-gradient(to right, #8FD3B8, #3FAF8D); border: none;"
        " border-radius: 8px; min-height: 14px; }"

        /* Boutons d'action */
        ".quick-button { background-image: none; background-color: #FFFFFF; border: 1px solid #BFE0D2;"
        " border-radius: 14px; box-shadow: none; padding: 12px 20px;"
        " transition: background-color 200ms ease, border-color 200ms ease, box-shadow 200ms ease; }"
        ".quick-button label { color: #1F3D33; font-size: 14px; font-weight: 700; }"
        ".quick-button:hover { background-image: none; background-color: #E8F6F0; border-color: #7CCDB1;"
        " box-shadow: 0 6px 14px rgba(35,132,106,0.15); }"
        ".quick-button:active { background-color: #CFEBDD; }"
        ".quick-primary { background-image: none; background-color: #23846A; border-color: #23846A; }"
        ".quick-primary label { color: #FFFFFF; }"
        ".quick-primary:hover { background-image: none; background-color: #1C6E58; border-color: #1C6E58; }"

        /* Pastilles d'etat */
        ".badge { border-radius: 999px; padding: 3px 12px; font-size: 12px; font-weight: 700; }"
        ".badge-vert { background-color: #D6F0DE; color: #1F6B4A; }"
        ".badge-rose { background-color: #F9D5E5; color: #8A2D55; }"
        ".badge-bleu { background-color: #D8E7FF; color: #2B4F96; }"
        ".badge-violet { background-color: #E6DCFA; color: #523A94; }"
        ".badge-jaune { background-color: #FFEBC2; color: #7A5200; }"
        ".badge-neutre { background-color: #E6F0EB; color: #3D5C50; }"

        /* Tableaux */
        ".table-head { background-color: #E1F2EA; color: #1F3D33; font-size: 12px; font-weight: 800;"
        " letter-spacing: 1px; padding: 11px 16px; }"
        ".table-cell { background-color: #FFFFFF; color: #2C4A3E; font-size: 14px; font-weight: 600;"
        " padding: 9px 16px; border-bottom: 1px solid #E8F3EE; }"
        ".table-alt { background-color: #F6FCF9; }"
        ".empty-state { color: #52776A; font-size: 15px; font-weight: 700; padding: 22px; }"

        /* Formulaires et dialogues */
        "entry, spinbutton { background-color: #FFFFFF; color: #1F3D33; border: 1px solid #BFE0D2;"
        " border-radius: 12px; padding: 9px 12px; box-shadow: none; }"
        "entry:focus, spinbutton:focus { border: 1px solid #23846A; box-shadow: 0 0 0 3px rgba(35,132,106,0.18); }"
        "spinbutton { padding: 0; }"
        "spinbutton entry { border: none; box-shadow: none; background-color: transparent; padding: 9px 12px; }"
        "spinbutton entry:focus { border: none; box-shadow: none; }"
        "spinbutton button { background-image: none; background-color: transparent; border: none; border-radius: 10px;"
        " box-shadow: none; padding: 6px 10px; min-width: 22px; }"
        "spinbutton button:hover { background-color: #E8F6F0; }"
        ".dialog-action-area { padding: 4px 24px 22px 24px; }"
        "combobox button { background-image: none; background-color: #FFFFFF; border: 1px solid #BFE0D2;"
        " border-radius: 12px; padding: 8px 12px; box-shadow: none; }"
        "combobox button:hover { border-color: #7CCDB1; }"
        "dialog button, messagedialog button { background-image: none; background-color: #FFFFFF; color: #1F3D33;"
        " border: 1px solid #BFE0D2; border-radius: 12px; box-shadow: none; padding: 9px 20px; font-weight: bold;"
        " transition: background-color 200ms ease; }"
        "dialog button:hover, messagedialog button:hover { background-image: none; background-color: #E8F6F0; }"
        "dialog button.suggested-action, messagedialog button.suggested-action { background-color: #23846A;"
        " color: #FFFFFF; border-color: #23846A; }"
        "dialog button.suggested-action label, messagedialog button.suggested-action label { color: #FFFFFF; }"
        "dialog button.suggested-action:hover { background-color: #1C6E58; }"
        ".config-title { color: #1F3D33; font-size: 24px; font-weight: 800; }"
        ".config-desc { color: #4A6A5E; font-size: 14px; }"
        ".champ-label { color: #2C4A3E; font-size: 13px; font-weight: 700; }";

    GError *erreur = NULL;
    gtk_css_provider_load_from_data(css, style, -1, &erreur);
    if (erreur != NULL)
    {
        g_warning("Style ParkEase : %s", erreur->message);
        g_error_free(erreur);
    }
    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(),
        GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(css);
}

/* ------------------------------------------------------------------ */
/*  Petits utilitaires de construction                                  */
/* ------------------------------------------------------------------ */
static void ajouter_classe(GtkWidget *w, const char *classe)
{
    gtk_style_context_add_class(gtk_widget_get_style_context(w), classe);
}

static GtkWidget *creer_label(const char *texte, const char *classe)
{
    GtkWidget *label = gtk_label_new(texte);
    if (classe != NULL)
        ajouter_classe(label, classe);
    gtk_widget_set_halign(label, GTK_ALIGN_START);
    return label;
}

static GtkWidget *creer_texte_long(const char *texte, const char *classe)
{
    GtkWidget *label = creer_label(texte, classe);
    gtk_label_set_line_wrap(GTK_LABEL(label), TRUE);
    gtk_label_set_xalign(GTK_LABEL(label), 0.0);
    return label;
}

static GtkWidget *creer_chip(const char *icone, int couleur, gboolean grand)
{
    char classe[16];
    GtkWidget *chip = gtk_label_new(icone);
    snprintf(classe, sizeof(classe), "chip-%d", couleur);
    ajouter_classe(chip, "chip");
    ajouter_classe(chip, classe);
    if (grand)
        ajouter_classe(chip, "chip-grand");
    gtk_widget_set_halign(chip, GTK_ALIGN_START);
    gtk_widget_set_valign(chip, GTK_ALIGN_CENTER);
    return chip;
}

static GtkWidget *creer_badge(const char *texte, const char *couleur)
{
    char classe[24];
    GtkWidget *badge = gtk_label_new(texte);
    snprintf(classe, sizeof(classe), "badge-%s", couleur);
    ajouter_classe(badge, "badge");
    ajouter_classe(badge, classe);
    gtk_widget_set_halign(badge, GTK_ALIGN_START);
    gtk_widget_set_valign(badge, GTK_ALIGN_CENTER);
    return badge;
}

static GtkWidget *creer_cadre_contenu(void)
{
    GtkWidget *cadre = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    ajouter_classe(cadre, "content-card");
    return cadre;
}

static GtkWidget *ajouter_titre_section(GtkWidget *zone, const char *texte)
{
    GtkWidget *label = creer_label(texte, "section-heading");
    gtk_box_pack_start(GTK_BOX(zone), label, FALSE, FALSE, 3);
    return label;
}

static GtkWidget *creer_bouton_action(const char *texte, GCallback callback,
                                      gpointer donnees, gboolean principal)
{
    GtkWidget *bouton = gtk_button_new_with_label(texte);
    ajouter_classe(bouton, "quick-button");
    if (principal)
        ajouter_classe(bouton, "quick-primary");
    g_signal_connect(bouton, "clicked", callback, donnees);
    return bouton;
}

static GtkWidget *ajouter_entete_page(GtkWidget *zone, const char *icone,
                                      int couleur, const char *titre,
                                      const char *description)
{
    GtkWidget *cadre = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
    GtkWidget *colonne = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);

    gtk_box_pack_start(GTK_BOX(colonne), creer_label(titre, "page-title"),
                       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(colonne), creer_texte_long(description, "page-subtitle"),
                       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(cadre), creer_chip(icone, couleur, TRUE),
                       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(cadre), colonne, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(zone), cadre, FALSE, FALSE, 4);
    return cadre;
}

/* ------------------------------------------------------------------ */
/*  Animations                                                          */
/* ------------------------------------------------------------------ */
static double adoucir(double t)
{
    double u = 1.0 - t;
    return 1.0 - u * u * u;
}

static void arreter_animation(GtkWidget *w)
{
    guint id = GPOINTER_TO_UINT(g_object_get_data(G_OBJECT(w), "anim-id"));
    if (id != 0)
    {
        gtk_widget_remove_tick_callback(w, id);
        g_object_set_data(G_OBJECT(w), "anim-id", NULL);
    }
}

/* Page : fondu + glissement */
typedef struct
{
    gint64 debut;
} AnimPage;

static gboolean tick_page(GtkWidget *w, GdkFrameClock *horloge, gpointer d)
{
    AnimPage *a = (AnimPage *)d;
    double t = (g_get_monotonic_time() - a->debut) / 380000.0;
    if (t > 1.0)
        t = 1.0;
    double e = adoucir(t);
    gtk_widget_set_opacity(w, e);
    gtk_widget_set_margin_top(w, (int)(26.0 * (1.0 - e)));
    if (t >= 1.0)
    {
        idTransition = 0;
        return G_SOURCE_REMOVE;
    }
    return G_SOURCE_CONTINUE;
}

static void animer_zone(GtkWidget *widget)
{
    if (idTransition != 0)
    {
        gtk_widget_remove_tick_callback(widget, idTransition);
        idTransition = 0;
    }
    AnimPage *a = g_new0(AnimPage, 1);
    a->debut = g_get_monotonic_time();
    gtk_widget_set_opacity(widget, 0.0);
    gtk_widget_set_margin_top(widget, 26);
    idTransition = gtk_widget_add_tick_callback(widget, tick_page, a, g_free);
}

/* Compteur : monte (ou descend) jusqu'a la nouvelle valeur */
typedef struct
{
    gint64 debut;
    double de;
    double vers;
} AnimValeur;

static gboolean tick_compteur(GtkWidget *w, GdkFrameClock *horloge, gpointer d)
{
    AnimValeur *a = (AnimValeur *)d;
    double t = (g_get_monotonic_time() - a->debut) / 750000.0;
    if (t > 1.0)
        t = 1.0;
    char texte[32];
    snprintf(texte, sizeof(texte), "%d",
             (int)(a->de + (a->vers - a->de) * adoucir(t) + 0.5));
    gtk_label_set_text(GTK_LABEL(w), texte);
    if (t >= 1.0)
    {
        g_object_set_data(G_OBJECT(w), "anim-id", NULL);
        return G_SOURCE_REMOVE;
    }
    return G_SOURCE_CONTINUE;
}

static void animer_compteur(GtkWidget *label, int vers)
{
    if (label == NULL)
        return;
    arreter_animation(label);
    AnimValeur *a = g_new0(AnimValeur, 1);
    a->debut = g_get_monotonic_time();
    a->de = atoi(gtk_label_get_text(GTK_LABEL(label)));
    a->vers = vers;
    guint id = gtk_widget_add_tick_callback(label, tick_compteur, a, g_free);
    g_object_set_data(G_OBJECT(label), "anim-id", GUINT_TO_POINTER(id));
}

/* Barre de progression : se remplit en douceur */
typedef struct
{
    gint64 debut;
    double de;
    double vers;
    GtkWidget *texte;
} AnimBarre;

static void liberer_anim_barre(gpointer d)
{
    AnimBarre *a = (AnimBarre *)d;
    if (a->texte != NULL)
        g_object_unref(a->texte);
    g_free(a);
}

static gboolean tick_barre(GtkWidget *w, GdkFrameClock *horloge, gpointer d)
{
    AnimBarre *a = (AnimBarre *)d;
    double t = (g_get_monotonic_time() - a->debut) / 900000.0;
    if (t > 1.0)
        t = 1.0;
    double f = a->de + (a->vers - a->de) * adoucir(t);
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(w), f);
    if (a->texte != NULL)
    {
        char texte[32];
        snprintf(texte, sizeof(texte), "%.0f %%", f * 100.0);
        gtk_label_set_text(GTK_LABEL(a->texte), texte);
    }
    if (t >= 1.0)
    {
        g_object_set_data(G_OBJECT(w), "anim-id", NULL);
        return G_SOURCE_REMOVE;
    }
    return G_SOURCE_CONTINUE;
}

static void animer_barre(GtkWidget *barre, GtkWidget *texte, double cible)
{
    if (barre == NULL)
        return;
    arreter_animation(barre);
    AnimBarre *a = g_new0(AnimBarre, 1);
    a->debut = g_get_monotonic_time();
    a->de = gtk_progress_bar_get_fraction(GTK_PROGRESS_BAR(barre));
    a->vers = cible;
    a->texte = texte != NULL ? g_object_ref(texte) : NULL;
    guint id = gtk_widget_add_tick_callback(barre, tick_barre, a,
                                            liberer_anim_barre);
    g_object_set_data(G_OBJECT(barre), "anim-id", GUINT_TO_POINTER(id));
}

/* ------------------------------------------------------------------ */
/*  Cartes et lignes de progression                                     */
/* ------------------------------------------------------------------ */
static GtkWidget *creer_carte_icone(const char *icone, int couleur,
                                    const char *titre, const char *valeur,
                                    GtkWidget **labelValeur)
{
    GtkWidget *carte = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    ajouter_classe(carte, "carte");
    gtk_widget_set_hexpand(carte, TRUE);

    gtk_box_pack_start(GTK_BOX(carte), creer_chip(icone, couleur, FALSE),
                       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(carte), creer_label(titre, "carte-titre"),
                       FALSE, FALSE, 6);
    *labelValeur = creer_label(valeur, "carte-valeur");
    gtk_box_pack_start(GTK_BOX(carte), *labelValeur, FALSE, FALSE, 0);
    return carte;
}

GtkWidget *creer_carte(const char *titre, const char *valeur,
                       GtkWidget **labelValeur)
{
    return creer_carte_icone("🅿️", 1, titre, valeur, labelValeur);
}

/* Titre + pourcentage + barre. La barre est animee a l'ouverture. */
static GtkWidget *creer_ligne_progression(const char *titre, int occupees,
                                          int total)
{
    GtkWidget *boite = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    GtkWidget *haut = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    GtkWidget *pct = creer_label("0 %", "taux-valeur");
    GtkWidget *barre = gtk_progress_bar_new();
    char detail[96];

    snprintf(detail, sizeof(detail), "%s  ·  %d / %d", titre, occupees, total);
    gtk_box_pack_start(GTK_BOX(haut), creer_label(detail, "page-subtitle"),
                       TRUE, TRUE, 0);
    gtk_box_pack_end(GTK_BOX(haut), pct, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(boite), haut, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(boite), barre, FALSE, FALSE, 0);

    animer_barre(barre, pct, total > 0 ? (double)occupees / total : 0.0);
    return boite;
}

/* ------------------------------------------------------------------ */
/*  Tableaux                                                            */
/* ------------------------------------------------------------------ */
static GtkWidget *creer_cellule_tableau(const char *texte, gboolean entete,
                                        int ligne)
{
    GtkWidget *label = gtk_label_new(texte);
    gtk_label_set_xalign(GTK_LABEL(label), 0.0);
    gtk_widget_set_hexpand(label, TRUE);
    gtk_widget_set_valign(label, GTK_ALIGN_FILL);
    ajouter_classe(label, entete ? "table-head" : "table-cell");
    if (!entete && ligne % 2 == 0)
        ajouter_classe(label, "table-alt");
    return label;
}

static GtkWidget *creer_cellule_badge(const char *texte, const char *couleur,
                                      int ligne)
{
    GtkWidget *boite = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_widget_set_hexpand(boite, TRUE);
    ajouter_classe(boite, "table-cell");
    if (ligne % 2 == 0)
        ajouter_classe(boite, "table-alt");
    gtk_box_pack_start(GTK_BOX(boite), creer_badge(texte, couleur),
                       FALSE, FALSE, 0);
    return boite;
}

static GtkWidget *creer_tableau(void)
{
    GtkWidget *grille = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grille), 0);
    gtk_grid_set_column_spacing(GTK_GRID(grille), 0);
    return grille;
}

static GtkWidget *creer_vide(const char *texte)
{
    return creer_label(texte, "empty-state");
}

static const char *texte_type(TypeVehicule t)
{
    return (t == VOITURE) ? "🚗  Voiture" : "🏍️  Moto";
}

/* ------------------------------------------------------------------ */
/*  Gestion de la zone centrale                                         */
/* ------------------------------------------------------------------ */
void vider_zone_centrale(void)
{
    /* Les anciens widgets du tableau de bord n'existent plus */
    labelTotalPlaces = NULL;
    labelVoitures = NULL;
    labelDisponibles = NULL;
    labelAttente = NULL;
    barreOccupation = NULL;
    labelTaux = NULL;

    GList *enfants = gtk_container_get_children(GTK_CONTAINER(zoneCentrale));
    GList *courant = enfants;

    while (courant != NULL)
    {
        gtk_widget_destroy(GTK_WIDGET(courant->data));
        courant = courant->next;
    }
    g_list_free(enfants);
}

static void marquer_menu(int index)
{
    pageCourante = index;
    for (int i = 0; i < 6; i++)
    {
        if (boutonsMenu[i] == NULL)
            continue;
        GtkStyleContext *ctx = gtk_widget_get_style_context(boutonsMenu[i]);
        if (i == index)
            gtk_style_context_add_class(ctx, "menu-actif");
        else
            gtk_style_context_remove_class(ctx, "menu-actif");
    }
}

static void rafraichir_page_courante(void)
{
    if (pageCourante == PAGE_ACCUEIL)
        actualiser_statistiques(parkingActuel);
    else if (pageCourante == PAGE_VEHICULES || pageCourante == PAGE_PLACES ||
             pageCourante == PAGE_ATTENTE || pageCourante == PAGE_STATISTIQUES)
        afficher_page(pageCourante, FALSE);
}

/* ------------------------------------------------------------------ */
/*  Statistiques                                                        */
/* ------------------------------------------------------------------ */
int compter_places_occupees(Place places[], int nombre)
{
    int compteur = 0;

    for (int i = 0; i < nombre; i++)
    {
        if (places[i].etat == OCCUPEE)
            compteur++;
    }
    return compteur;
}

static int compter_attente(void)
{
    return compterFile(&parkingActuel->attenteVoitures.abonnes) +
           compterFile(&parkingActuel->attenteVoitures.ordinaires) +
           compterFile(&parkingActuel->attenteMotos.abonnes) +
           compterFile(&parkingActuel->attenteMotos.ordinaires);
}

void actualiser_statistiques(Parking *parking)
{
    if (parking == NULL)
        return;

    int totalPlaces = parking->nbVoitures + parking->nbMotos;
    int voituresPresentes = compter_places_occupees(parking->voitures,
                                                    parking->nbVoitures);
    int motosPresentes = compter_places_occupees(parking->motos,
                                                 parking->nbMotos);
    int totalOccupes = voituresPresentes + motosPresentes;
    int placesDisponibles = totalPlaces - totalOccupes;
    int totalAttente = compter_attente();

    animer_compteur(labelTotalPlaces, totalPlaces);
    animer_compteur(labelVoitures, voituresPresentes);
    animer_compteur(labelDisponibles, placesDisponibles);
    animer_compteur(labelAttente, totalAttente);
    animer_barre(barreOccupation, labelTaux,
                 totalPlaces > 0 ? (double)totalOccupes / totalPlaces : 0.0);
}

/* ------------------------------------------------------------------ */
/*  Formulaire d'entree                                                 */
/* ------------------------------------------------------------------ */
static void afficher_message(GtkWindow *parent, GtkMessageType type,
                             const char *message)
{
    GtkWidget *msg = gtk_message_dialog_new(parent, GTK_DIALOG_MODAL, type,
                                            GTK_BUTTONS_OK, "%s", message);
    gtk_dialog_run(GTK_DIALOG(msg));
    gtk_widget_destroy(msg);
}

static GtkWidget *creer_entete_dialogue(const char *icone, int couleur,
                                        const char *titre,
                                        const char *description)
{
    GtkWidget *ligne = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 14);
    GtkWidget *colonne = gtk_box_new(GTK_ORIENTATION_VERTICAL, 3);

    gtk_box_pack_start(GTK_BOX(colonne), creer_label(titre, "config-title"),
                       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(colonne), creer_texte_long(description, "config-desc"),
                       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(ligne), creer_chip(icone, couleur, TRUE),
                       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(ligne), colonne, TRUE, TRUE, 0);
    return ligne;
}

static void marquer_bouton_principal(GtkWidget *dialog)
{
    GtkWidget *ok = gtk_dialog_get_widget_for_response(GTK_DIALOG(dialog),
                                                       GTK_RESPONSE_ACCEPT);
    if (ok != NULL)
        ajouter_classe(ok, "suggested-action");
    gtk_dialog_set_default_response(GTK_DIALOG(dialog), GTK_RESPONSE_ACCEPT);
}

void enregistrer_entree(GtkDialog *dialog, gint reponse, gpointer donnees)
{
    if (reponse != GTK_RESPONSE_ACCEPT)
    {
        gtk_widget_destroy(GTK_WIDGET(dialog));
        return;
    }

    const char *matricule = gtk_entry_get_text(GTK_ENTRY(champMatricule));

    /* Verifier le matricule */
    if (strlen(matricule) == 0)
    {
        afficher_message(GTK_WINDOW(dialog), GTK_MESSAGE_WARNING,
                         "Veuillez saisir un matricule.");
        return;
    }

    if (strlen(matricule) >= MATRICULE_LEN)
    {
        afficher_message(GTK_WINDOW(dialog), GTK_MESSAGE_WARNING,
                         "Le matricule est trop long.");
        return;
    }

    int type = gtk_combo_box_get_active(GTK_COMBO_BOX(choixType));
    int statut = gtk_combo_box_get_active(GTK_COMBO_BOX(choixStatut));

    if (type == -1 || statut == -1)
        return;

    Vehicule v = {0};
    strcpy(v.matricule, matricule);
    v.type = (type == 0) ? VOITURE : MOTO;
    v.statut = (statut == 0) ? ORDINAIRE : ABONNE;

    int resultat = entrerVehicule(parkingActuel, v);

    if (resultat == 1 || resultat == 2)
    {
        const char *message =
            (resultat == 1)
                ? "Entrée effectuée avec succès !"
                : "Parking complet : véhicule ajouté à la file d'attente.";

        rafraichir_page_courante();
        afficher_message(GTK_WINDOW(dialog), GTK_MESSAGE_INFO, message);
        gtk_widget_destroy(GTK_WIDGET(dialog));
    }
    else
    {
        afficher_message(GTK_WINDOW(dialog), GTK_MESSAGE_WARNING,
                         "Impossible d'enregistrer ce véhicule.");
    }
}

void ouvrir_formulaire_entree(GtkWidget *bouton, gpointer donnees)
{
    GtkWidget *dialog = gtk_dialog_new_with_buttons(
        "Entrée d'un véhicule",
        GTK_WINDOW(fenetrePrincipale),
        GTK_DIALOG_MODAL,
        "Annuler", GTK_RESPONSE_CANCEL,
        "Enregistrer", GTK_RESPONSE_ACCEPT,
        NULL);
    marquer_bouton_principal(dialog);
    gtk_window_set_position(GTK_WINDOW(dialog), GTK_WIN_POS_CENTER_ON_PARENT);

    GtkWidget *contenu = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    GtkWidget *boite = gtk_box_new(GTK_ORIENTATION_VERTICAL, 18);
    gtk_container_set_border_width(GTK_CONTAINER(boite), 24);

    gtk_box_pack_start(GTK_BOX(boite),
                       creer_entete_dialogue("🟢", 3, "Nouvelle entrée",
                                             "Renseignez le véhicule qui entre dans le parking."),
                       FALSE, FALSE, 0);

    GtkWidget *grille = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grille), 8);
    gtk_grid_set_column_spacing(GTK_GRID(grille), 16);

    champMatricule = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(champMatricule),
                                   "Ex : 123 TUN 4567");
    gtk_entry_set_activates_default(GTK_ENTRY(champMatricule), TRUE);
    gtk_widget_set_hexpand(champMatricule, TRUE);

    choixType = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(choixType), "Voiture");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(choixType), "Moto");
    gtk_combo_box_set_active(GTK_COMBO_BOX(choixType), 0);

    choixStatut = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(choixStatut), "Ordinaire");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(choixStatut), "Abonné");
    gtk_combo_box_set_active(GTK_COMBO_BOX(choixStatut), 0);

    gtk_grid_attach(GTK_GRID(grille), creer_label("MATRICULE", "champ-label"), 0, 0, 2, 1);
    gtk_grid_attach(GTK_GRID(grille), champMatricule, 0, 1, 2, 1);
    gtk_grid_attach(GTK_GRID(grille), creer_label("TYPE DE VÉHICULE", "champ-label"), 0, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grille), creer_label("STATUT DU CLIENT", "champ-label"), 1, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grille), choixType, 0, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grille), choixStatut, 1, 3, 1, 1);
    gtk_widget_set_margin_top(gtk_grid_get_child_at(GTK_GRID(grille), 0, 2), 10);
    gtk_widget_set_margin_top(gtk_grid_get_child_at(GTK_GRID(grille), 1, 2), 10);
    gtk_grid_set_column_homogeneous(GTK_GRID(grille), TRUE);

    gtk_box_pack_start(GTK_BOX(boite), grille, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(contenu), boite, TRUE, TRUE, 0);
    gtk_window_set_default_size(GTK_WINDOW(dialog), 470, -1);

    g_signal_connect(dialog, "response", G_CALLBACK(enregistrer_entree), NULL);
    gtk_widget_show_all(dialog);
    gtk_widget_grab_focus(champMatricule);
}

/* ------------------------------------------------------------------ */
/*  Formulaire de sortie                                                */
/* ------------------------------------------------------------------ */
void enregistrer_sortie(GtkDialog *dialog, gint reponse, gpointer donnees)
{
    if (reponse != GTK_RESPONSE_ACCEPT)
    {
        gtk_widget_destroy(GTK_WIDGET(dialog));
        return;
    }

    const char *matricule = gtk_entry_get_text(GTK_ENTRY(champMatriculeSortie));

    if (strlen(matricule) == 0)
    {
        afficher_message(GTK_WINDOW(dialog), GTK_MESSAGE_WARNING,
                         "Veuillez saisir un matricule.");
        return;
    }

    Vehicule v;

    /* Verifier que le vehicule existe */
    if (!rechercherVehicule(parkingActuel, matricule, &v))
    {
        afficher_message(GTK_WINDOW(dialog), GTK_MESSAGE_WARNING,
                         "Véhicule introuvable !");
        return;
    }

    /* Calculer le prix avant la sortie */
    long minutes = 0;
    long prix = calculerPrix(v, time(NULL), tarifsActuels, &minutes);

    /* Effectuer la sortie */
    int resultat = sortirVehicule(parkingActuel, matricule, tarifsActuels);

    if (resultat == 1)
    {
        char dureeFormatee[50];
        char message[200];

        rafraichir_page_courante();
        formaterDuree(minutes, dureeFormatee, sizeof(dureeFormatee));
        snprintf(message, sizeof(message),
                 "Sortie effectuée avec succès !\n"
                 "Durée : %s\n"
                 "Montant : %ld millimes",
                 dureeFormatee, prix);
        afficher_message(GTK_WINDOW(dialog), GTK_MESSAGE_INFO, message);
        gtk_widget_destroy(GTK_WIDGET(dialog));
    }
    else
    {
        afficher_message(GTK_WINDOW(dialog), GTK_MESSAGE_WARNING,
                         "Impossible d'enregistrer cette sortie.");
    }
}

void ouvrir_formulaire_sortie(GtkWidget *bouton, gpointer donnees)
{
    GtkWidget *dialog = gtk_dialog_new_with_buttons(
        "Sortie d'un véhicule",
        GTK_WINDOW(fenetrePrincipale),
        GTK_DIALOG_MODAL,
        "Annuler", GTK_RESPONSE_CANCEL,
        "Confirmer la sortie", GTK_RESPONSE_ACCEPT,
        NULL);
    marquer_bouton_principal(dialog);
    gtk_window_set_position(GTK_WINDOW(dialog), GTK_WIN_POS_CENTER_ON_PARENT);

    GtkWidget *contenu = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    GtkWidget *boite = gtk_box_new(GTK_ORIENTATION_VERTICAL, 18);
    gtk_container_set_border_width(GTK_CONTAINER(boite), 24);

    gtk_box_pack_start(GTK_BOX(boite),
                       creer_entete_dialogue("🚪", 5, "Sortie du parking",
                                             "Saisissez le matricule du véhicule qui quitte le parking."),
                       FALSE, FALSE, 0);

    champMatriculeSortie = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(champMatriculeSortie),
                                   "Ex : 123 TUN 4567");
    gtk_entry_set_activates_default(GTK_ENTRY(champMatriculeSortie), TRUE);

    GtkWidget *champ = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_box_pack_start(GTK_BOX(champ), creer_label("MATRICULE", "champ-label"),
                       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(champ), champMatriculeSortie, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(boite), champ, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(contenu), boite, TRUE, TRUE, 0);
    gtk_window_set_default_size(GTK_WINDOW(dialog), 470, -1);

    g_signal_connect(dialog, "response", G_CALLBACK(enregistrer_sortie), NULL);
    gtk_widget_show_all(dialog);
    gtk_widget_grab_focus(champMatriculeSortie);
}

/* ------------------------------------------------------------------ */
/*  Page : tableau de bord                                              */
/* ------------------------------------------------------------------ */
void ouvrir_page_dashboard(GtkWidget *widget, gpointer data)
{
    if (parkingActuel == NULL)
        return;
    afficher_page(PAGE_ACCUEIL, TRUE);
}

static void afficher_accueil(GtkWidget *zone, GtkWidget *fenetre)
{
    GtkWidget *entete = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_box_pack_start(GTK_BOX(entete),
                       creer_label("Bonjour et bienvenue sur ParkEase", "page-title"),
                       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(entete),
                       creer_texte_long("Suivez les places en temps réel, gérez les entrées, "
                                        "les sorties et les files d'attente.",
                                        "page-subtitle"),
                       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(zone), entete, FALSE, FALSE, 4);

    ajouter_titre_section(zone, "Vue d'ensemble");

    GtkWidget *ligne = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 16);
    gtk_box_set_homogeneous(GTK_BOX(ligne), TRUE);
    gtk_box_pack_start(GTK_BOX(ligne),
                       creer_carte_icone("🅿️", 3, "CAPACITÉ TOTALE", "0", &labelTotalPlaces),
                       TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(ligne),
                       creer_carte_icone("🚗", 2, "VOITURES PRÉSENTES", "0", &labelVoitures),
                       TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(ligne),
                       creer_carte_icone("✅", 1, "PLACES DISPONIBLES", "0", &labelDisponibles),
                       TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(ligne),
                       creer_carte_icone("⏳", 6, "EN ATTENTE", "0", &labelAttente),
                       TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(zone), ligne, FALSE, FALSE, 4);

    /* Taux d'occupation */
    GtkWidget *cadreTaux = creer_cadre_contenu();
    GtkWidget *hautTaux = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    labelTaux = creer_label("0 %", "taux-valeur");
    gtk_box_pack_start(GTK_BOX(hautTaux),
                       creer_label("TAUX D'OCCUPATION", "carte-titre"), TRUE, TRUE, 0);
    gtk_box_pack_end(GTK_BOX(hautTaux), labelTaux, FALSE, FALSE, 0);
    barreOccupation = gtk_progress_bar_new();
    gtk_box_pack_start(GTK_BOX(cadreTaux), hautTaux, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(cadreTaux), barreOccupation, FALSE, FALSE, 4);
    gtk_box_pack_start(GTK_BOX(zone), cadreTaux, FALSE, FALSE, 4);

    ajouter_titre_section(zone, "Accès rapide");

    GtkWidget *actions = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_box_pack_start(GTK_BOX(actions),
                       creer_bouton_action("＋  Enregistrer une entrée",
                                           G_CALLBACK(ouvrir_formulaire_entree), fenetre, TRUE),
                       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(actions),
                       creer_bouton_action("Enregistrer une sortie",
                                           G_CALLBACK(ouvrir_formulaire_sortie), fenetre, FALSE),
                       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(actions),
                       creer_bouton_action("Consulter les véhicules",
                                           G_CALLBACK(ouvrir_page_vehicules), NULL, FALSE),
                       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(zone), actions, FALSE, FALSE, 4);

    actualiser_statistiques(parkingActuel);
}

/* ------------------------------------------------------------------ */
/*  Page : statistiques                                                 */
/* ------------------------------------------------------------------ */
void afficher_page_statistiques(GtkWidget *zone)
{
    if (parkingActuel == NULL)
        return;

    int totalPlaces = parkingActuel->nbVoitures + parkingActuel->nbMotos;
    int voitures = compter_places_occupees(parkingActuel->voitures,
                                           parkingActuel->nbVoitures);
    int motos = compter_places_occupees(parkingActuel->motos,
                                        parkingActuel->nbMotos);
    int occupees = voitures + motos;
    int libres = totalPlaces - occupees;
    int attente = compter_attente();

    ajouter_entete_page(zone, "📊", 6, "Statistiques du parking",
                        "Une vue claire sur l'occupation et l'activité du parking.");

    GtkWidget *grille = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grille), 16);
    gtk_grid_set_column_spacing(GTK_GRID(grille), 16);
    gtk_grid_set_column_homogeneous(GTK_GRID(grille), TRUE);

    const char *noms[] = {
        "CAPACITÉ TOTALE", "VOITURES PRÉSENTES", "MOTOS PRÉSENTES",
        "PLACES OCCUPÉES", "PLACES DISPONIBLES", "VÉHICULES EN ATTENTE"};
    int valeurs[] = {totalPlaces, voitures, motos, occupees, libres, attente};
    const char *icones[] = {"🅿️", "🚗", "🏍️", "🔴", "✅", "⏳"};
    int couleurs[] = {3, 2, 4, 5, 1, 6};

    for (int i = 0; i < 6; i++)
    {
        GtkWidget *valeur = NULL;
        GtkWidget *carte = creer_carte_icone(icones[i], couleurs[i], noms[i],
                                             "0", &valeur);
        gtk_grid_attach(GTK_GRID(grille), carte, i % 3, i / 3, 1, 1);
        animer_compteur(valeur, valeurs[i]);
    }
    gtk_box_pack_start(GTK_BOX(zone), grille, FALSE, FALSE, 4);

    GtkWidget *cadre = creer_cadre_contenu();
    ajouter_titre_section(cadre, "Taux d'occupation");
    gtk_box_pack_start(GTK_BOX(cadre),
                       creer_ligne_progression("Parking complet", occupees, totalPlaces),
                       FALSE, FALSE, 4);
    gtk_box_pack_start(GTK_BOX(cadre),
                       creer_ligne_progression("Voitures", voitures, parkingActuel->nbVoitures),
                       FALSE, FALSE, 4);
    gtk_box_pack_start(GTK_BOX(cadre),
                       creer_ligne_progression("Motos", motos, parkingActuel->nbMotos),
                       FALSE, FALSE, 4);
    gtk_box_pack_start(GTK_BOX(zone), cadre, FALSE, FALSE, 4);
}

/* ------------------------------------------------------------------ */
/*  Page : files d'attente                                              */
/* ------------------------------------------------------------------ */
void afficher_file_gtk(GtkWidget *zone, File *file, const char *titre)
{
    GtkWidget *cadre = creer_cadre_contenu();
    GtkWidget *haut = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    int nombre = compterFile(file);
    char compteur[40];

    snprintf(compteur, sizeof(compteur), "%d en attente", nombre);
    gtk_box_pack_start(GTK_BOX(haut), creer_label(titre, "section-heading"),
                       TRUE, TRUE, 0);
    gtk_box_pack_end(GTK_BOX(haut),
                     creer_badge(compteur, nombre > 0 ? "jaune" : "vert"),
                     FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(cadre), haut, FALSE, FALSE, 2);

    GtkWidget *tableau = creer_tableau();
    const char *colonnes[] = {"RANG", "MATRICULE", "TYPE", "PRIORITÉ"};
    for (int c = 0; c < 4; c++)
        gtk_grid_attach(GTK_GRID(tableau),
                        creer_cellule_tableau(colonnes[c], TRUE, 0),
                        c, 0, 1, 1);

    int ligne = 1;
    NoeudFile *courant = file->tete;
    while (courant != NULL)
    {
        Vehicule v = courant->vehicule;
        char rang[16];
        snprintf(rang, sizeof(rang), "%d", ligne);

        gtk_grid_attach(GTK_GRID(tableau),
                        creer_cellule_tableau(rang, FALSE, ligne), 0, ligne, 1, 1);
        gtk_grid_attach(GTK_GRID(tableau),
                        creer_cellule_tableau(v.matricule, FALSE, ligne), 1, ligne, 1, 1);
        gtk_grid_attach(GTK_GRID(tableau),
                        creer_cellule_tableau(texte_type(v.type), FALSE, ligne), 2, ligne, 1, 1);
        gtk_grid_attach(GTK_GRID(tableau),
                        creer_cellule_badge(v.statut == ABONNE ? "Abonné" : "Ordinaire",
                                            v.statut == ABONNE ? "violet" : "neutre", ligne),
                        3, ligne, 1, 1);
        ligne++;
        courant = courant->suivant;
    }

    if (ligne == 1)
        gtk_box_pack_start(GTK_BOX(cadre),
                           creer_vide("✓  Aucun véhicule dans cette file"),
                           FALSE, FALSE, 5);
    else
        gtk_box_pack_start(GTK_BOX(cadre), tableau, FALSE, FALSE, 5);
    gtk_box_pack_start(GTK_BOX(zone), cadre, FALSE, FALSE, 4);
}

void afficher_page_attente(GtkWidget *zone)
{
    if (parkingActuel == NULL)
        return;

    ajouter_entete_page(zone, "⏳", 5, "Gestion des files d'attente",
                        "Les abonnés sont identifiés séparément des utilisateurs ordinaires.");

    afficher_file_gtk(zone, &parkingActuel->attenteVoitures.abonnes,
                      "🚗  Voitures • Abonnés");
    afficher_file_gtk(zone, &parkingActuel->attenteVoitures.ordinaires,
                      "🚗  Voitures • Ordinaires");
    afficher_file_gtk(zone, &parkingActuel->attenteMotos.abonnes,
                      "🏍️  Motos • Abonnés");
    afficher_file_gtk(zone, &parkingActuel->attenteMotos.ordinaires,
                      "🏍️  Motos • Ordinaires");
}

/* ------------------------------------------------------------------ */
/*  Page : places                                                       */
/* ------------------------------------------------------------------ */
static void ajouter_table_places(GtkWidget *zone, Place places[], int nombre,
                                 const char *titre)
{
    GtkWidget *cadre = creer_cadre_contenu();
    ajouter_titre_section(cadre, titre);

    GtkWidget *grille = creer_tableau();
    const char *colonnes[] = {"NUMÉRO", "ÉTAT", "MATRICULE"};
    for (int c = 0; c < 3; c++)
        gtk_grid_attach(GTK_GRID(grille),
                        creer_cellule_tableau(colonnes[c], TRUE, 0),
                        c, 0, 1, 1);

    int libres = 0;
    for (int i = 0; i < nombre; i++)
    {
        char numero[24];
        snprintf(numero, sizeof(numero), "%d", places[i].numero);
        gboolean libre = places[i].etat != OCCUPEE;
        const char *matricule = libre ? "—" : places[i].matricule;

        if (libre)
            libres++;

        gtk_grid_attach(GTK_GRID(grille),
                        creer_cellule_tableau(numero, FALSE, i + 1), 0, i + 1, 1, 1);
        gtk_grid_attach(GTK_GRID(grille),
                        creer_cellule_badge(libre ? "Libre" : "Occupée",
                                            libre ? "vert" : "rose", i + 1),
                        1, i + 1, 1, 1);
        gtk_grid_attach(GTK_GRID(grille),
                        creer_cellule_tableau(matricule, FALSE, i + 1), 2, i + 1, 1, 1);
    }

    char resume[100];
    snprintf(resume, sizeof(resume), "%d place(s) libre(s) sur %d", libres, nombre);
    gtk_box_pack_start(GTK_BOX(cadre), creer_label(resume, "page-subtitle"),
                       FALSE, FALSE, 2);
    gtk_box_pack_start(GTK_BOX(cadre),
                       creer_ligne_progression("Occupation", nombre - libres, nombre),
                       FALSE, FALSE, 4);
    if (nombre > 0)
        gtk_box_pack_start(GTK_BOX(cadre), grille, FALSE, FALSE, 5);
    else
        gtk_box_pack_start(GTK_BOX(cadre),
                           creer_vide("Aucune place configurée pour cette zone."),
                           FALSE, FALSE, 5);
    gtk_box_pack_start(GTK_BOX(zone), cadre, FALSE, FALSE, 4);
}

void afficher_liste_places(GtkWidget *zone)
{
    if (parkingActuel == NULL)
        return;

    ajouter_entete_page(zone, "🅿️", 4, "Places disponibles",
                        "Consultez l'état de chaque emplacement pour les voitures et les motos.");

    ajouter_table_places(zone, parkingActuel->voitures, parkingActuel->nbVoitures,
                         "🚗  Zone de stationnement des voitures");
    ajouter_table_places(zone, parkingActuel->motos, parkingActuel->nbMotos,
                         "🏍️  Zone de stationnement des motos");
}

/* ------------------------------------------------------------------ */
/*  Page : vehicules                                                    */
/* ------------------------------------------------------------------ */
void afficher_liste_vehicules(GtkWidget *zone)
{
    if (parkingActuel == NULL)
        return;

    ajouter_entete_page(zone, "🚘", 2, "Gestion des véhicules",
                        "Retrouvez les véhicules actuellement stationnés dans le parking.");

    GtkWidget *cadre = creer_cadre_contenu();
    GtkWidget *haut = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *tableau = creer_tableau();

    const char *colonnes[] = {"MATRICULE", "TYPE", "STATUT", "PLACE"};
    for (int i = 0; i < 4; i++)
        gtk_grid_attach(GTK_GRID(tableau),
                        creer_cellule_tableau(colonnes[i], TRUE, 0), i, 0, 1, 1);

    int ligne = 1;
    NoeudListe *courant = parkingActuel->vehicules;
    while (courant != NULL)
    {
        Vehicule v = courant->vehicule;
        char place[24];
        snprintf(place, sizeof(place), "%d", v.numeroPlace);

        gtk_grid_attach(GTK_GRID(tableau),
                        creer_cellule_tableau(v.matricule, FALSE, ligne), 0, ligne, 1, 1);
        gtk_grid_attach(GTK_GRID(tableau),
                        creer_cellule_tableau(texte_type(v.type), FALSE, ligne), 1, ligne, 1, 1);
        gtk_grid_attach(GTK_GRID(tableau),
                        creer_cellule_badge(v.statut == ABONNE ? "Abonné" : "Ordinaire",
                                            v.statut == ABONNE ? "violet" : "neutre", ligne),
                        2, ligne, 1, 1);
        gtk_grid_attach(GTK_GRID(tableau),
                        creer_cellule_tableau(place, FALSE, ligne), 3, ligne, 1, 1);
        ligne++;
        courant = courant->suivant;
    }

    char compteur[40];
    snprintf(compteur, sizeof(compteur), "%d véhicule(s)", ligne - 1);
    gtk_box_pack_start(GTK_BOX(haut), creer_label("Véhicules présents", "section-heading"),
                       TRUE, TRUE, 0);
    gtk_box_pack_end(GTK_BOX(haut), creer_badge(compteur, "bleu"), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(cadre), haut, FALSE, FALSE, 2);

    if (ligne == 1)
        gtk_box_pack_start(GTK_BOX(cadre),
                           creer_vide("🚗  Aucun véhicule n'est actuellement stationné."),
                           FALSE, FALSE, 8);
    else
        gtk_box_pack_start(GTK_BOX(cadre), tableau, FALSE, FALSE, 5);

    gtk_box_pack_start(GTK_BOX(zone), cadre, FALSE, FALSE, 4);

    GtkWidget *action = creer_bouton_action("＋  Enregistrer un véhicule",
                                            G_CALLBACK(ouvrir_formulaire_entree),
                                            fenetrePrincipale, TRUE);
    gtk_widget_set_halign(action, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(zone), action, FALSE, FALSE, 4);
}

/* ------------------------------------------------------------------ */
/*  Pages : entree et sortie                                            */
/* ------------------------------------------------------------------ */
static void construire_page_entree(GtkWidget *zone)
{
    ajouter_entete_page(zone, "🟢", 3, "Enregistrer une entrée",
                        "Ajoutez un véhicule au parking et choisissez son type et son statut.");

    GtkWidget *cadre = creer_cadre_contenu();
    ajouter_titre_section(cadre, "Nouvelle entrée");
    gtk_box_pack_start(GTK_BOX(cadre),
                       creer_texte_long("Préparez les informations du véhicule : matricule, "
                                        "voiture ou moto, abonné ou ordinaire.",
                                        "page-subtitle"),
                       FALSE, FALSE, 4);

    GtkWidget *badges = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_box_pack_start(GTK_BOX(badges), creer_badge("🚗 Voiture ou 🏍️ Moto", "bleu"), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(badges), creer_badge("Ordinaire ou Abonné", "violet"), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(badges), creer_badge("File d'attente si complet", "jaune"), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(cadre), badges, FALSE, FALSE, 4);

    GtkWidget *action = creer_bouton_action("＋  Ouvrir le formulaire d'entrée",
                                            G_CALLBACK(ouvrir_formulaire_entree),
                                            fenetrePrincipale, TRUE);
    gtk_widget_set_halign(action, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(cadre), action, FALSE, FALSE, 8);
    gtk_box_pack_start(GTK_BOX(zone), cadre, FALSE, FALSE, 4);
}

static void construire_page_sortie(GtkWidget *zone)
{
    ajouter_entete_page(zone, "🚪", 5, "Enregistrer une sortie",
                        "Libérez une place en enregistrant le départ d'un véhicule.");

    GtkWidget *cadre = creer_cadre_contenu();
    ajouter_titre_section(cadre, "Sortie du parking");
    gtk_box_pack_start(GTK_BOX(cadre),
                       creer_texte_long("Saisissez le matricule du véhicule qui quitte le parking. "
                                        "Les places et les statistiques seront actualisées.",
                                        "page-subtitle"),
                       FALSE, FALSE, 4);

    char pointe[64];
    snprintf(pointe, sizeof(pointe), "Heures de pointe : %dh – %dh",
             tarifsActuels.peakDebut, tarifsActuels.peakFin);
    GtkWidget *badges = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_box_pack_start(GTK_BOX(badges), creer_badge("Tarif calculé automatiquement", "vert"), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(badges), creer_badge(pointe, "jaune"), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(cadre), badges, FALSE, FALSE, 4);

    GtkWidget *action = creer_bouton_action("↗  Ouvrir le formulaire de sortie",
                                            G_CALLBACK(ouvrir_formulaire_sortie),
                                            fenetrePrincipale, TRUE);
    gtk_widget_set_halign(action, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(cadre), action, FALSE, FALSE, 8);
    gtk_box_pack_start(GTK_BOX(zone), cadre, FALSE, FALSE, 4);
}

/* ------------------------------------------------------------------ */
/*  Navigation                                                          */
/* ------------------------------------------------------------------ */
static void afficher_page(int index, gboolean animer)
{
    vider_zone_centrale();
    marquer_menu(index);

    switch (index)
    {
    case PAGE_ACCUEIL:
        afficher_accueil(zoneCentrale, fenetrePrincipale);
        break;
    case PAGE_VEHICULES:
        afficher_liste_vehicules(zoneCentrale);
        break;
    case PAGE_ENTREE:
        construire_page_entree(zoneCentrale);
        break;
    case PAGE_PLACES:
        afficher_liste_places(zoneCentrale);
        break;
    case PAGE_ATTENTE:
        afficher_page_attente(zoneCentrale);
        break;
    case PAGE_STATISTIQUES:
        afficher_page_statistiques(zoneCentrale);
        break;
    case PAGE_SORTIE:
        construire_page_sortie(zoneCentrale);
        break;
    }

    gtk_widget_show_all(zoneCentrale);
    if (animer)
        animer_zone(zoneCentrale);
}

void ouvrir_page_vehicules(GtkWidget *bouton, gpointer donnees)
{
    afficher_page(PAGE_VEHICULES, TRUE);
}

void ouvrir_page_places(GtkWidget *bouton, gpointer donnees)
{
    afficher_page(PAGE_PLACES, TRUE);
}

void ouvrir_page_attente(GtkWidget *bouton, gpointer donnees)
{
    afficher_page(PAGE_ATTENTE, TRUE);
}

void ouvrir_page_statistiques(GtkWidget *bouton, gpointer donnees)
{
    afficher_page(PAGE_STATISTIQUES, TRUE);
}

static void ouvrir_page_entree(GtkWidget *bouton, gpointer donnees)
{
    afficher_page(PAGE_ENTREE, TRUE);
}

static void ouvrir_page_sortie(GtkWidget *bouton, gpointer donnees)
{
    afficher_page(PAGE_SORTIE, TRUE);
}

/* Annuler la derniere operation */
static void callback_annuler(GtkWidget *bouton, gpointer donnees)
{
    if (parkingActuel == NULL)
        return;

    /* Verifier si la pile est vide */
    if (parkingActuel->historiqueAnnulation == NULL)
    {
        GtkWidget *dialogue = gtk_message_dialog_new(
            GTK_WINDOW(fenetrePrincipale),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_INFO,
            GTK_BUTTONS_OK,
            "Aucune operation a annuler !");

        gtk_dialog_run(GTK_DIALOG(dialogue));
        gtk_widget_destroy(dialogue);
        return;
    }

    /* Demander confirmation */
    GtkWidget *dialogue = gtk_message_dialog_new(
        GTK_WINDOW(fenetrePrincipale),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_QUESTION,
        GTK_BUTTONS_NONE,
        "Annuler la derniere operation ?");

    gtk_message_dialog_format_secondary_text(
        GTK_MESSAGE_DIALOG(dialogue),
        "Le parking sera restaure a son etat precedent.");

    gtk_dialog_add_buttons(
        GTK_DIALOG(dialogue),
        "Non", GTK_RESPONSE_CANCEL,
        "Oui, annuler", GTK_RESPONSE_ACCEPT,
        NULL);

    int reponse = gtk_dialog_run(GTK_DIALOG(dialogue));
    gtk_widget_destroy(dialogue);

    if (reponse == GTK_RESPONSE_ACCEPT)
    {
        /* Effectuer l'annulation */
        annulerDerniereOperation(parkingActuel);

        /* Sauvegarder le nouvel etat */
        sauvegarder(parkingActuel);

        /* Actualiser la page */
        afficher_page(pageCourante, FALSE);

        /* Message de confirmation */
        GtkWidget *message = gtk_message_dialog_new(
            GTK_WINDOW(fenetrePrincipale),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_INFO,
            GTK_BUTTONS_OK,
            "Derniere operation annulee avec succes !");

        gtk_dialog_run(GTK_DIALOG(message));
        gtk_widget_destroy(message);
    }
}

/* Bouton de navigation : pastille coloree + libelle */
static GtkWidget *creer_bouton_navigation(const char *icone, int couleur,
                                          const char *texte,
                                          const char *classe)
{
    GtkWidget *bouton = gtk_button_new();
    GtkWidget *contenu = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    GtkWidget *labelTexte = gtk_label_new(texte);

    gtk_widget_set_halign(labelTexte, GTK_ALIGN_START);
    gtk_widget_set_valign(labelTexte, GTK_ALIGN_CENTER);
    gtk_box_pack_start(GTK_BOX(contenu), creer_chip(icone, couleur, FALSE),
                       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(contenu), labelTexte, TRUE, TRUE, 0);
    gtk_container_add(GTK_CONTAINER(bouton), contenu);

    ajouter_classe(bouton, "menu-item");
    if (classe != NULL)
        ajouter_classe(bouton, classe);
    gtk_widget_set_halign(bouton, GTK_ALIGN_FILL);
    gtk_widget_set_hexpand(bouton, TRUE);
    gtk_widget_set_tooltip_text(bouton, texte);
    return bouton;
}

/* =========================================
   QUITTER PARK EASE AVEC CONFIRMATION
   ========================================= */

static void quitter_application(GtkWidget *widget, gpointer data)
{
    GtkWidget *dialogue = gtk_message_dialog_new(
        GTK_WINDOW(fenetrePrincipale),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_QUESTION,
        GTK_BUTTONS_NONE,
        "Voulez-vous vraiment quitter ParkEase ?");

    gtk_message_dialog_format_secondary_text(
        GTK_MESSAGE_DIALOG(dialogue),
        "Vos donnees seront sauvegardees automatiquement.");

    gtk_dialog_add_buttons(
        GTK_DIALOG(dialogue),
        "Annuler", GTK_RESPONSE_CANCEL,
        "Quitter", GTK_RESPONSE_ACCEPT,
        NULL);

    int reponse = gtk_dialog_run(GTK_DIALOG(dialogue));

    gtk_widget_destroy(dialogue);

    if (reponse == GTK_RESPONSE_ACCEPT)
    {
        /* Sauvegarder les donnees */
        sauvegarder(parkingActuel);

        /* Fermer la fenetre */
        gtk_widget_destroy(fenetrePrincipale);
    }
}

/* Sauvegarde avant fermeture de la fenetre */
static gboolean sauvegarder_avant_fermeture(
    GtkWidget *widget,
    GdkEvent *event,
    gpointer data)
{
    sauvegarder(parkingActuel);

    return FALSE;
}

void afficher_interface(int argc, char *argv[], Parking *parking,
                        Tarification tarifs)
{
    gtk_init(&argc, &argv);
    parkingActuel = parking;
    tarifsActuels = tarifs;

    /* Fenetre principale */
    GtkWidget *fenetre = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    fenetrePrincipale = fenetre;
    gtk_window_set_title(GTK_WINDOW(fenetre), "ParkEase");
    gtk_window_set_default_size(GTK_WINDOW(fenetre), 1180, 740);
    gtk_widget_set_size_request(fenetre, 1100, 620);
    gtk_window_set_position(GTK_WINDOW(fenetre), GTK_WIN_POS_CENTER);
    appliquer_style();

    GtkWidget *conteneur = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_container_add(GTK_CONTAINER(fenetre), conteneur);

    /* Barre laterale */
    GtkWidget *sidebar = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_widget_set_size_request(sidebar, 250, -1);
    ajouter_classe(sidebar, "sidebar");
    gtk_box_pack_start(GTK_BOX(conteneur), sidebar, FALSE, FALSE, 0);

    GtkWidget *logo = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    GtkWidget *logoTextes = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_box_pack_start(GTK_BOX(logoTextes), creer_label("ParkEase", "logo-titre"),
                       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(logoTextes), creer_label("Gestion de parking", "logo-sous"),
                       FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(logo), creer_chip("🅿️", 3, TRUE), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(logo), logoTextes, TRUE, TRUE, 0);
    gtk_widget_set_margin_bottom(logo, 18);
    gtk_box_pack_start(GTK_BOX(sidebar), logo, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(sidebar), creer_label("NAVIGATION", "sidebar-caption"),
                       FALSE, FALSE, 2);

    const char *icones[] = {"🏠", "🚗", "🟢", "🅿️", "⏳", "📊"};
    const char *menus[] = {
        "Tableau de bord",
        "Gestion des véhicules",
        "Entrer véhicule",
        "Places disponibles",
        "File d'attente",
        "Statistiques"};
    GCallback actions[] = {
        G_CALLBACK(ouvrir_page_dashboard),
        G_CALLBACK(ouvrir_page_vehicules),
        G_CALLBACK(ouvrir_page_entree),
        G_CALLBACK(ouvrir_page_places),
        G_CALLBACK(ouvrir_page_attente),
        G_CALLBACK(ouvrir_page_statistiques)};
    int couleurs[] = {1, 2, 3, 4, 5, 6};

    for (int i = 0; i < 6; i++)
    {
        GtkWidget *bouton = creer_bouton_navigation(icones[i], couleurs[i],
                                                    menus[i], NULL);
        boutonsMenu[i] = bouton;
        gtk_box_pack_start(GTK_BOX(sidebar), bouton, FALSE, FALSE, 2);
        g_signal_connect(bouton, "clicked", actions[i], fenetre);
    }

    /* Bouton ANNULER */
    GtkWidget *boutonAnnuler = creer_bouton_navigation(
        "↶", 6, "Annuler dernière opération", "menu-sortie");

    gtk_box_pack_end(
        GTK_BOX(sidebar),
        boutonAnnuler,
        FALSE,
        FALSE,
        4);

    g_signal_connect(
        boutonAnnuler,
        "clicked",
        G_CALLBACK(callback_annuler),
        NULL);

    GtkWidget *boutonSortie = creer_bouton_navigation("🚪", 5, "Sortie véhicule",
                                                      "menu-sortie");
    boutonsMenu[PAGE_SORTIE] = boutonSortie;
    gtk_box_pack_end(GTK_BOX(sidebar), boutonSortie, FALSE, FALSE, 4);
    g_signal_connect(boutonSortie, "clicked", G_CALLBACK(ouvrir_page_sortie), fenetre);
    /* Bouton QUITTER */
    GtkWidget *boutonQuitter = creer_bouton_navigation(
        "❌", 6, "Quitter ParkEase", "menu-sortie");

    gtk_box_pack_end(
        GTK_BOX(sidebar),
        boutonQuitter,
        FALSE,
        FALSE,
        8);

    g_signal_connect(
        boutonQuitter,
        "clicked",
        G_CALLBACK(quitter_application),
        NULL);

    /* Zone centrale defilante */
    zoneCentrale = gtk_box_new(GTK_ORIENTATION_VERTICAL, 18);
    ajouter_classe(zoneCentrale, "zone-centrale");

    GtkWidget *defilement = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(defilement),
                                   GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_container_add(GTK_CONTAINER(defilement), zoneCentrale);
    gtk_box_pack_start(GTK_BOX(conteneur), defilement, TRUE, TRUE, 0);

    /* Page d'accueil */
    marquer_menu(PAGE_ACCUEIL);
    afficher_accueil(zoneCentrale, fenetre);

    g_signal_connect(
        fenetre,
        "delete-event",
        G_CALLBACK(sauvegarder_avant_fermeture),
        NULL);

    g_signal_connect(
        fenetre,
        "destroy",
        G_CALLBACK(gtk_main_quit),
        NULL);
    gtk_widget_show_all(fenetre);
    animer_zone(zoneCentrale);
    gtk_main();
}
