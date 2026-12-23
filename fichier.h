/* ===== ETUDIANT 3 : sauvegarde et chargement ===== */
#ifndef FICHIER_H
#define FICHIER_H
#include "vente.h"

int charger(Catalogue *c, Historique *h);              /* 0 si erreur */
int sauvegarder(const Catalogue *c, const Historique *h);
#endif
