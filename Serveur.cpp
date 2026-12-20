#include "Serveur.h"

#include <iostream>

Serveur::Serveur(const std::string& numeroSerie, const std::string& marque,
                 const std::string& modele, int anneeAcquisition, double prixAchat,
                 int nbCoeurs, double stockageTo, bool estVirtualise)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      nbCoeurs_(validerStrictPositif(nbCoeurs, "Le nombre de coeurs")),
      stockageTo_(validerStrictPositif(stockageTo, "Le stockage")),
      estVirtualise_(estVirtualise) {}

int Serveur::getNbCoeurs() const { return nbCoeurs_; }
double Serveur::getStockageTo() const { return stockageTo_; }
bool Serveur::getEstVirtualise() const { return estVirtualise_; }

// 10 % du prix d'achat + 15 par coeur au-dela de 16 ; 0 si hors service.
double Serveur::calculerCoutMaintenance() const {
    if (estHorsService()) {
        return 0.0;
    }
    double cout = 0.10 * getPrixAchat();
    if (nbCoeurs_ > 16) {
        cout += 15.0 * (nbCoeurs_ - 16);
    }
    return cout;
}

std::string Serveur::getCategorie() const { return "Serveur"; }

void Serveur::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: CPU=" << nbCoeurs_ << " coeurs | Stockage="
              << formater(stockageTo_, 1) << " To | Virtualise="
              << (estVirtualise_ ? "Oui" : "Non") << '\n';
}
