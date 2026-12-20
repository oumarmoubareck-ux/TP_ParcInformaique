#ifndef PARCINFORMATIQUE_H
#define PARCINFORMATIQUE_H

#include "Equipement.h"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

/// Gestionnaire du parc : POSSEDE les equipements (composition via unique_ptr).
/// Il ne depend que de l'interface abstraite Equipement (principe Ouvert/Ferme).
class ParcInformatique {
public:
    ParcInformatique() = default;
    ParcInformatique(const ParcInformatique&) = delete;            // copie interdite
    ParcInformatique& operator=(const ParcInformatique&) = delete; // copie interdite
    ~ParcInformatique() = default; // unique_ptr libere tout (destructeur virtuel de Equipement)

    /// Ajoute l'equipement (le parc en devient proprietaire).
    /// @return false si pointeur nul ou numero de serie deja present (l'objet est alors detruit).
    bool ajouterEquipement(std::unique_ptr<Equipement> equipement);

    /// Pointeurs bruts NON proprietaires (nullptr si introuvable).
    Equipement* rechercherParId(int id) const;
    Equipement* rechercherParNumeroSerie(const std::string& sn) const;

    /// @return true si supprime, false si introuvable.
    bool supprimerEquipement(int id);

    void afficherInventaire() const;
    void afficherParEtat(EtatEquipement etat) const;

    double calculerCoutTotalAcquisition() const;
    double calculerCoutTotalMaintenance() const;
    std::size_t getNbEquipements() const;

private:
    std::vector<std::unique_ptr<Equipement>> equipements_;
};

#endif // PARCINFORMATIQUE_H
