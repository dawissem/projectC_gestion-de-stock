/* ===== ETUDIANT 2 : gestion des ventes ===== */
#ifndef VENTE_H
#define VENTE_H
#include "produit.h"

typedef struct {
    int idProduit;
    char nomProduit[NOM_MAX];
    int quantiteVendue;
    long long prixUnitaire;
} LigneVente;

typedef struct {
    int idVente;
    char date[11];             /* AAAA-MM-JJ */
    LigneVente *lignes;
    int nombreLignes;
    long long montantTotal;
} Vente;

typedef struct {
    Vente *items;
    size_t taille, capacite;
} Historique;

int historique_ajouter(Historique *h, const Vente *v); /* prend v->lignes */
void historique_liberer(Historique *h);
void vente_afficher(const Vente *v);
int menu_vente(Catalogue *c, Historique *h);           /* 1 si confirmee */
#endif
