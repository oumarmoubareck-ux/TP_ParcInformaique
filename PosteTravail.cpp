#include "PosteTravail.h"

#include <iostream>
#include <stdexcept>

PosteTravail::PosteTravail(const std::string& numeroSerie, const std::string& marque,
                           const std::string& modele, int anneeAcquisition, double prixAchat,
                           const std::string& os, int ramGo, const std::string& utilisateur)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      os_(os),
      ramGo_(validerStrictPositif(ramGo, "La RAM")),
      utilisateur_(utilisateur) {}

const std::string& PosteTravail::getOs() const { return os_; }
int PosteTravail::getRamGo() const { return ramGo_; }
const std::string& PosteTravail::getUtilisateur() const { return utilisateur_; }

void PosteTravail::affecterUtilisateur(const std::string& nom) {
    if (nom.empty()) {
        throw std::invalid_argument("Le nom de l'utilisateur ne doit pas etre vide");
    }
    utilisateur_ = nom;
}

// 5 % du prix d'achat + 25 si RAM > 32 Go ; 0 si hors service.
double PosteTravail::calculerCoutMaintenance() const {
    if (estHorsService()) {
        return 0.0;
    }
    double cout = 0.05 * getPrixAchat();
    if (ramGo_ > 32) {
        cout += 25.0;
    }
    return cout;
}

std::string PosteTravail::getCategorie() const { return "Poste de travail"; }

void PosteTravail::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: OS=" << os_ << " | RAM=" << ramGo_
              << " Go | Utilisateur=" << utilisateur_ << '\n';
}
