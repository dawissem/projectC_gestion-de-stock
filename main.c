 /* ===== TRAVAIL COMMUN : menu, demarrage et fermeture ===== */
#include <stdio.h>
#include "fichier.h"
#include "stock.h"

int main(void)
{
    Catalogue c = {0};
    Historique h = {0};
    int choix, code = 0;

    if (!charger(&c, &h)) {
        /* on quitte sans sauvegarder pour ne rien ecraser */
        puts("Erreur : fichier de donnees illisible ou corrompu.");
        catalogue_liberer(&c);
        historique_liberer(&h);
        return 1;
    }
    do {
        puts("\n********************************\n"
             "*         STOCKMANAGER         *\n"
             "********************************\n"
             "*  1. Produits                 *\n"
             "*  2. Vente                    *\n"
             "*  3. Historique               *\n"
             "*  4. Stock et alertes         *\n"
             "*  5. Statistiques             *\n"
             "*  6. Sauvegarder              *\n"
             "*  0. Quitter                  *\n"
             "********************************");
        choix = lire_entier("Choix : ", 0, 6);
        int modifie = 0;
        switch (choix) {
        case 1: modifie = menu_produits(&c); break;          /* Etudiant 1 */
        case 2: modifie = menu_vente(&c, &h); break;         /* Etudiant 2 */
        case 3: afficher_historique(&h); break;              /* Etudiant 3 */
        case 4: modifie = menu_stock(&c); break;             /* Etudiant 3 */
        case 5: afficher_statistiques(&c, &h); break;        /* Etudiant 3 */
        case 6: if (sauvegarder(&c, &h)) puts("Sauvegarde OK."); break;
        }
        if (modifie) sauvegarder(&c, &h);
    } while (choix != 0);

    if (!sauvegarder(&c, &h)) code = 1;
    catalogue_liberer(&c);
    historique_liberer(&h);
    return code;
}
