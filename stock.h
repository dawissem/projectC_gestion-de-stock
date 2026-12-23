/* ===== ETUDIANT 3 : stocks et statistiques ===== */
#ifndef STOCK_H
#define STOCK_H
#include "vente.h"

int menu_stock(Catalogue *c);     /* 1 si reapprovisionnement */
void afficher_historique(const Historique *h);
void afficher_statistiques(const Catalogue *c, const Historique *h);
#endif
