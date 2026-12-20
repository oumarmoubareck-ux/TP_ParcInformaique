#ifndef EQUIPEMENTRESEAU_H
#define EQUIPEMENTRESEAU_H

#include "Equipement.h"

#include <string>

class EquipementReseau : public Equipement {
public:
    EquipementReseau(const std::string& numeroSerie, const std::string& marque,
                     const std::string& modele, int anneeAcquisition, double prixAchat,
                     int nbPorts, double debitGbps, const std::string& adresseIP);

    int getNbPorts() const;
    double getDebitGbps() const;
    const std::string& getAdresseIP() const;

    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;
    void afficherInfos() const override;

private:
    int nbPorts_;
    double debitGbps_;
    std::string adresseIP_;
};

#endif // EQUIPEMENTRESEAU_H
