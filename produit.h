/* ===== ETUDIANT 1 : gestion des produits ===== */
#ifndef PRODUIT_H
#define PRODUIT_H
#include <stddef.h>

#define NOM_MAX 50
#define PRIX_MAX 100000000LL   /* en centimes */
#define QTE_MAX 1000000

typedef struct {
    int id;
    char nom[NOM_MAX];
    char categorie[NOM_MAX];
    long long prix;            /* en centimes */
    int quantite;
    int seuilAlerte;
} Produit;

typedef struct {
    Produit *items;
    size_t taille, capacite;
} Catalogue;

/* Saisies (communes aux trois modules) */
int lire_entier(const char *message, int min, int max);
void lire_texte(const char *message, char *dest, size_t taille);
long long lire_montant(const char *message);

int catalogue_ajouter(Catalogue *c, const Produit *p);   /* 1 si succes */
Produit *catalogue_trouver(Catalogue *c, int id);        /* NULL si absent */
void produit_afficher(const Produit *p);
void catalogue_liberer(Catalogue *c);
int menu_produits(Catalogue *c);   /* 1 si le catalogue doit etre sauvegarde */
#endif
