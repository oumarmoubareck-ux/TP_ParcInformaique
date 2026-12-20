#ifndef POSTETRAVAIL_H
#define POSTETRAVAIL_H

#include "Equipement.h"

#include <string>

class PosteTravail : public Equipement {
public:
    PosteTravail(const std::string& numeroSerie, const std::string& marque,
                 const std::string& modele, int anneeAcquisition, double prixAchat,
                 const std::string& os, int ramGo,
                 const std::string& utilisateur = "Non affecte");

    const std::string& getOs() const;
    int getRamGo() const;
    const std::string& getUtilisateur() const;
    void affecterUtilisateur(const std::string& nom);

    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;
    void afficherInfos() const override;

private:
    std::string os_;
    int ramGo_;
    std::string utilisateur_;
};

#endif // POSTETRAVAIL_H
