/* ===== ETUDIANT 3 : stocks et statistiques ===== */
#include <stdio.h>
#include "stock.h"

/* --- Reapprovisionnement et alertes --- */
int menu_stock(Catalogue *c)
{
    int choix = lire_entier("\n1 Reapprovisionner  2 Alertes  0 Retour : ", 0, 2);
    if (choix == 1) {
        Produit *p = catalogue_trouver(c, lire_entier("Id : ", 1, QTE_MAX));
        if (!p) puts("Introuvable.");
        else if (p->quantite >= QTE_MAX) puts("Stock maximal atteint.");
        else {
            p->quantite += lire_entier("Quantite recue : ", 1, QTE_MAX - p->quantite);
            produit_afficher(p);
            return 1;
        }
    } else if (choix == 2) {
        int n = 0;
        for (size_t i = 0; i < c->taille; i++)
            if (c->items[i].quantite <= c->items[i].seuilAlerte) {
                produit_afficher(&c->items[i]);
                n++;
            }
        if (!n) puts("Aucune alerte.");
    }
    return 0;
}

/* --- Historique des ventes --- */
void afficher_historique(const Historique *h)
{
    if (!h->taille) puts("Aucune vente.");
    for (size_t i = 0; i < h->taille; i++) vente_afficher(&h->items[i]);
}

/* --- Valeur du stock et chiffre d'affaires --- */
void afficher_statistiques(const Catalogue *c, const Historique *h)
{
    long long valeur = 0, ca = 0;
    for (size_t i = 0; i < c->taille; i++)
        valeur += c->items[i].prix * c->items[i].quantite;
    for (size_t i = 0; i < h->taille; i++) ca += h->items[i].montantTotal;
    printf("Valeur du stock : %lld.%02lld\n", valeur / 100, valeur % 100);
    printf("Chiffre d'affaires : %lld.%02lld\n", ca / 100, ca % 100);
}
