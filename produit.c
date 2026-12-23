/* ===== ETUDIANT 1 : gestion des produits ===== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "produit.h"

/* ---------- Saisies ---------- */
static void vider(void)              /* jette le reste de la ligne */
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

int lire_entier(const char *message, int min, int max)
{
    int v, ok;
    for (;;) {
        printf("%s", message);
        ok = scanf("%d", &v);
        if (ok == EOF) exit(EXIT_SUCCESS);
        vider();
        if (ok == 1 && v >= min && v <= max) return v;
        puts("Saisie invalide.");
    }
}

void lire_texte(const char *message, char *dest, size_t taille)
{
    for (;;) {
        printf("%s", message);
        if (!fgets(dest, (int)taille, stdin)) exit(EXIT_SUCCESS);
        if (!strchr(dest, '\n')) vider();
        dest[strcspn(dest, "\n")] = '\0';     /* enleve Entree */
        if (dest[0] && !strchr(dest, ';')) return;
        puts("Texte invalide.");
    }
}

long long lire_montant(const char *message)
{
    double v;
    int ok;
    for (;;) {
        printf("%s", message);
        ok = scanf("%lf", &v);
        if (ok == EOF) exit(EXIT_SUCCESS);
        vider();
        if (ok == 1 && v >= 0.01 && v <= PRIX_MAX / 100.0)
            return (long long)(v * 100 + 0.5);    /* en centimes */
        puts("Montant invalide.");
    }
}

/* ---------- Catalogue ---------- */
Produit *catalogue_trouver(Catalogue *c, int id)
{
    for (size_t i = 0; i < c->taille; i++)
        if (c->items[i].id == id) return &c->items[i];
    return NULL;
}

int catalogue_ajouter(Catalogue *c, const Produit *p)
{
    /* controles (utiles aussi au chargement du fichier) */
    if (p->id <= 0 || p->prix <= 0 || p->prix > PRIX_MAX) return 0;
    if (p->quantite < 0 || p->quantite > QTE_MAX) return 0;
    if (p->seuilAlerte < 0 || p->seuilAlerte > QTE_MAX) return 0;
    if (catalogue_trouver(c, p->id)) return 0;        /* id unique */

    if (c->taille == c->capacite) {                    /* tableau plein */
        size_t cap = c->capacite + 10;
        Produit *t = realloc(c->items, cap * sizeof *t);
        if (!t) {
            puts("Erreur memoire.");
            return 0;
        }
        c->items = t;
        c->capacite = cap;
    }
    c->items[c->taille++] = *p;
    return 1;
}

void catalogue_liberer(Catalogue *c)
{
    free(c->items);
    c->items = NULL;
    c->taille = c->capacite = 0;
}

void produit_afficher(const Produit *p)
{
    printf("#%d | %s | %s | %lld.%02lld | qte %d | seuil %d\n", p->id, p->nom,
           p->categorie, p->prix / 100, p->prix % 100,
           p->quantite, p->seuilAlerte);
}

/* ---------- Actions du menu ---------- */
static void saisir_champs(Produit *p)
{
    lire_texte("Nom : ", p->nom, NOM_MAX);
    lire_texte("Categorie : ", p->categorie, NOM_MAX);
    p->prix = lire_montant("Prix : ");
    p->quantite = lire_entier("Quantite : ", 0, QTE_MAX);
    p->seuilAlerte = lire_entier("Seuil d'alerte : ", 0, QTE_MAX);
}

static int ajouter(Catalogue *c)
{
    Produit p;
    p.id = lire_entier("Id : ", 1, QTE_MAX);
    if (catalogue_trouver(c, p.id)) {
        puts("Id deja utilise.");
        return 0;
    }
    saisir_champs(&p);
    return catalogue_ajouter(c, &p);
}

static void afficher_tous(const Catalogue *c)
{
    if (c->taille == 0) puts("Aucun produit.");
    for (size_t i = 0; i < c->taille; i++) produit_afficher(&c->items[i]);
}

static Produit *demander_produit(Catalogue *c)
{
    Produit *p = catalogue_trouver(c, lire_entier("Id : ", 1, QTE_MAX));
    if (p) produit_afficher(p);
    else puts("Introuvable.");
    return p;
}

static void chercher_nom(const Catalogue *c)
{
    char nom[NOM_MAX];
    int trouve = 0;
    lire_texte("Nom : ", nom, NOM_MAX);
    for (size_t i = 0; i < c->taille; i++)
        if (strstr(c->items[i].nom, nom)) {
            produit_afficher(&c->items[i]);
            trouve = 1;
        }
    if (!trouve) puts("Introuvable.");
}

static int modifier(Catalogue *c)
{
    Produit *p = demander_produit(c);
    if (!p) return 0;
    saisir_champs(p);                  /* l'id ne change pas */
    return 1;
}

static int supprimer(Catalogue *c)
{
    Produit *p = demander_produit(c);
    if (!p) return 0;
    /* on decale les produits suivants d'une place */
    for (size_t i = (size_t)(p - c->items); i + 1 < c->taille; i++)
        c->items[i] = c->items[i + 1];
    c->taille--;
    puts("Produit supprime.");
    return 1;
}

static int trier(Catalogue *c)         /* tri a bulles */
{
    int choix = lire_entier("1 Nom  2 Prix  3 Quantite : ", 1, 3);
    for (size_t i = 0; i < c->taille; i++)
        for (size_t j = 0; j + 1 < c->taille - i; j++) {
            Produit *a = &c->items[j], *b = &c->items[j + 1];
            if ((choix == 1 && strcmp(a->nom, b->nom) > 0) ||
                (choix == 2 && a->prix > b->prix) ||
                (choix == 3 && a->quantite > b->quantite)) {
                Produit tmp = *a;
                *a = *b;
                *b = tmp;
            }
        }
    afficher_tous(c);
    return 1;
}

/* ---------- Sous-menu ---------- */
int menu_produits(Catalogue *c)        /* 1 = il faut sauvegarder */
{
    puts("\n1 Ajouter  2 Afficher  3 Chercher par id  4 Chercher par nom"
         "\n5 Modifier  6 Supprimer  7 Trier  0 Retour");
    switch (lire_entier("Choix : ", 0, 7)) {
    case 1: return ajouter(c);
    case 2: afficher_tous(c); break;
    case 3: demander_produit(c); break;
    case 4: chercher_nom(c); break;
    case 5: return modifier(c);
    case 6: return supprimer(c);
    case 7: return trier(c);
    }
    return 0;
}
