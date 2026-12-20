#include "EquipementReseau.h"

#include <cstdio>
#include <iostream>
#include <stdexcept>

namespace {
// Verifie un format IPv4 simple "a.b.c.d" avec 0 <= a,b,c,d <= 255.
const std::string& validerIPv4(const std::string& ip) {
    int a = 0, b = 0, c = 0, d = 0;
    char reste = 0;
    const int lus = std::sscanf(ip.c_str(), "%d.%d.%d.%d%c", &a, &b, &c, &d, &reste);
    const bool ok = (lus == 4) && a >= 0 && a <= 255 && b >= 0 && b <= 255 &&
                    c >= 0 && c <= 255 && d >= 0 && d <= 255;
    if (!ok) {
        throw std::invalid_argument("Adresse IP invalide : \"" + ip + "\"");
    }
    return ip;
}
} // namespace

EquipementReseau::EquipementReseau(const std::string& numeroSerie, const std::string& marque,
                                   const std::string& modele, int anneeAcquisition,
                                   double prixAchat, int nbPorts, double debitGbps,
                                   const std::string& adresseIP)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      nbPorts_(validerStrictPositif(nbPorts, "Le nombre de ports")),
      debitGbps_(validerStrictPositif(debitGbps, "Le debit")),
      adresseIP_(validerIPv4(adresseIP)) {}

int EquipementReseau::getNbPorts() const { return nbPorts_; }
double EquipementReseau::getDebitGbps() const { return debitGbps_; }
const std::string& EquipementReseau::getAdresseIP() const { return adresseIP_; }

// 7 % du prix d'achat + 5 par port si debit >= 10 Gbps ; 0 si hors service.
double EquipementReseau::calculerCoutMaintenance() const {
    if (estHorsService()) {
        return 0.0;
    }
    double cout = 0.07 * getPrixAchat();
    if (debitGbps_ >= 10.0) {
        cout += 5.0 * nbPorts_;
    }
    return cout;
}

std::string EquipementReseau::getCategorie() const { return "Equipement reseau"; }

void EquipementReseau::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: Ports=" << nbPorts_ << " | Debit=" << formater(debitGbps_, 1)
              << " Gbps | IP Admin=" << adresseIP_ << '\n';
}
