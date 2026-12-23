/* ===== ETUDIANT 2 : gestion des ventes ===== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "vente.h"

/* --- Historique en memoire --- */
int historique_ajouter(Historique *h, const Vente *v)
{
    if (h->taille == h->capacite) {
        size_t cap = h->capacite ? h->capacite * 2 : 8;
        Vente *t = realloc(h->items, cap * sizeof *t);
        if (!t) {
            puts("Erreur memoire.");
            return 0;
        }
        h->items = t;
        h->capacite = cap;
    }
    h->items[h->taille++] = *v;
    return 1;
}

void historique_liberer(Historique *h)
{
    for (size_t i = 0; i < h->taille; i++) free(h->items[i].lignes);
    free(h->items);
    h->items = NULL;
    h->taille = h->capacite = 0;
}

/* --- Ticket de caisse --- */
void vente_afficher(const Vente *v)
{
    printf("\n--- Vente %d du %s ---\n", v->idVente, v->date);
    for (int i = 0; i < v->nombreLignes; i++) {
        const LigneVente *l = &v->lignes[i];
        long long st = l->prixUnitaire * l->quantiteVendue;
        printf("%s x%d = %lld.%02lld\n", l->nomProduit, l->quantiteVendue,
               st / 100, st % 100);
    }
    printf("TOTAL : %lld.%02lld\n", v->montantTotal / 100, v->montantTotal % 100);
}

/* --- Panier : controle du stock --- */
static void panier_ajouter(Vente *v, Catalogue *c)
{
    Produit *p = catalogue_trouver(c, lire_entier("Id produit : ", 1, QTE_MAX));
    if (!p) {
        puts("Produit introuvable.");
        return;
    }
    int i = 0;
    while (i < v->nombreLignes && v->lignes[i].idProduit != p->id) i++;
    int deja = i < v->nombreLignes ? v->lignes[i].quantiteVendue : 0;
    if (p->quantite - deja <= 0) {
        puts("Stock insuffisant.");
        return;
    }
    printf("Disponible : %d\n", p->quantite - deja);
    int q = lire_entier("Quantite : ", 1, QTE_MAX);
    if (q > p->quantite - deja) {
        puts("Stock insuffisant.");
        return;
    }
    if (i == v->nombreLignes) {
        LigneVente *t = realloc(v->lignes, (size_t)(i + 1) * sizeof *t);
        if (!t) {
            puts("Erreur memoire.");
            return;
        }
        v->lignes = t;
        t[i].idProduit = p->id;
        strcpy(t[i].nomProduit, p->nom);
        t[i].quantiteVendue = 0;
        t[i].prixUnitaire = p->prix;
        v->nombreLignes++;
    }
    v->lignes[i].quantiteVendue += q;
    v->montantTotal += v->lignes[i].prixUnitaire * q;
}

/* --- Confirmation ou annulation --- */
int menu_vente(Catalogue *c, Historique *h)
{
    Vente v = {0};
    time_t now = time(NULL);
    strftime(v.date, sizeof v.date, "%Y-%m-%d", localtime(&now));
    v.idVente = 1;
    for (size_t i = 0; i < h->taille; i++)
        if (h->items[i].idVente >= v.idVente) v.idVente = h->items[i].idVente + 1;

    do {
        panier_ajouter(&v, c);
        printf("Total du panier : %lld.%02lld\n",
               v.montantTotal / 100, v.montantTotal % 100);
    } while (lire_entier("Ajouter un autre produit ? (1 oui, 0 non) : ", 0, 1));

    if (v.nombreLignes) {
        vente_afficher(&v);
        if (lire_entier("Confirmer ? (1 oui, 0 non) : ", 0, 1) &&
            historique_ajouter(h, &v)) {
            /* le stock ne change qu'apres confirmation */
            for (int i = 0; i < v.nombreLignes; i++)
                catalogue_trouver(c, v.lignes[i].idProduit)->quantite -=
                    v.lignes[i].quantiteVendue;
            puts("Vente enregistree.");
            return 1;
        }
    }
    free(v.lignes);
    puts("Vente annulee.");
    return 0;
}
