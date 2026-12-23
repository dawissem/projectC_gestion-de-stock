/* ===== ETUDIANT 3 : sauvegarde et chargement ===== */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fichier.h"

#define F_PRODUITS "data/produits.txt"
#define F_VENTES "data/ventes.txt"

static int complete(const char *ligne, int n)
{
    return n > 0 && (ligne[n] == '\n' || ligne[n] == '\0');
}

/* --- Chargement --- */
static int charger_produits(Catalogue *c)
{
    FILE *f = fopen(F_PRODUITS, "r");
    if (!f) return errno == ENOENT;      /* premier lancement */
    char ligne[256];
    int ok = 1;
    while (ok && fgets(ligne, sizeof ligne, f)) {
        Produit p;
        int n = 0;
        ok = sscanf(ligne, "%d;%49[^;];%49[^;];%lld;%d;%d%n", &p.id, p.nom,
                    p.categorie, &p.prix, &p.quantite, &p.seuilAlerte, &n) == 6
             && complete(ligne, n) && catalogue_ajouter(c, &p);
    }
    if (ferror(f)) ok = 0;
    if (fclose(f) != 0) ok = 0;
    return ok;
}

static int charger_ventes(Historique *h)
{
    FILE *f = fopen(F_VENTES, "r");
    if (!f) return errno == ENOENT;
    char ligne[256];
    int ok = 1;
    while (ok && fgets(ligne, sizeof ligne, f)) {
        Vente v = {0};
        int n = 0;
        ok = sscanf(ligne, "V;%d;%10[^;];%d;%lld%n", &v.idVente, v.date,
                    &v.nombreLignes, &v.montantTotal, &n) == 4
             && complete(ligne, n) && v.idVente > 0 && v.montantTotal > 0
             && v.nombreLignes > 0 && v.nombreLignes <= 10000;
        if (!ok) break;
        v.lignes = malloc((size_t)v.nombreLignes * sizeof *v.lignes);
        ok = v.lignes != NULL;
        for (int i = 0; ok && i < v.nombreLignes; i++) {
            LigneVente *l = &v.lignes[i];
            n = 0;
            ok = fgets(ligne, sizeof ligne, f) != NULL
                 && sscanf(ligne, "L;%d;%49[^;];%d;%lld%n", &l->idProduit,
                           l->nomProduit, &l->quantiteVendue,
                           &l->prixUnitaire, &n) == 4
                 && complete(ligne, n) && l->quantiteVendue > 0
                 && l->prixUnitaire > 0;
        }
        if (ok) ok = historique_ajouter(h, &v);
        if (!ok) free(v.lignes);
    }
    if (ferror(f)) ok = 0;
    if (fclose(f) != 0) ok = 0;
    return ok;
}

int charger(Catalogue *c, Historique *h)
{
    return charger_produits(c) && charger_ventes(h);
}

/* --- Sauvegarde --- */
static int fermer(FILE *f)
{
    int ok = !ferror(f);
    return fclose(f) == 0 && ok;
}

int sauvegarder(const Catalogue *c, const Historique *h)
{
    FILE *f = fopen(F_PRODUITS, "w");
    int ok = f != NULL;
    if (ok) {
        for (size_t i = 0; i < c->taille; i++) {
            const Produit *p = &c->items[i];
            fprintf(f, "%d;%s;%s;%lld;%d;%d\n", p->id, p->nom, p->categorie,
                    p->prix, p->quantite, p->seuilAlerte);
        }
        ok = fermer(f);
    }
    f = ok ? fopen(F_VENTES, "w") : NULL;
    ok = f != NULL;
    if (ok) {
        for (size_t i = 0; i < h->taille; i++) {
            const Vente *v = &h->items[i];
            fprintf(f, "V;%d;%s;%d;%lld\n", v->idVente, v->date,
                    v->nombreLignes, v->montantTotal);
            for (int j = 0; j < v->nombreLignes; j++) {
                const LigneVente *l = &v->lignes[j];
                fprintf(f, "L;%d;%s;%d;%lld\n", l->idProduit, l->nomProduit,
                        l->quantiteVendue, l->prixUnitaire);
            }
        }
        ok = fermer(f);
    }
    if (!ok) puts("Erreur de sauvegarde (le dossier data existe-t-il ?).");
    return ok;
}
