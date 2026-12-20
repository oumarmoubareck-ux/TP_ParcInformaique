#include "ParcInformatique.h"

#include <algorithm>
#include <iostream>
#include <utility>

namespace {
const std::string SEPARATEUR(80, '-');
const std::string DOUBLE_SEPARATEUR(80, '=');
} // namespace

bool ParcInformatique::ajouterEquipement(std::unique_ptr<Equipement> equipement) {
    if (!equipement) {
        return false;
    }
    if (rechercherParNumeroSerie(equipement->getNumeroSerie()) != nullptr) {
        return false; // doublon : "equipement" est detruit en sortant de la fonction
    }
    equipements_.push_back(std::move(equipement));
    return true;
}

Equipement* ParcInformatique::rechercherParId(int id) const {
    const auto it = std::find_if(equipements_.begin(), equipements_.end(),
                                 [id](const std::unique_ptr<Equipement>& e) {
                                     return e->getId() == id;
                                 });
    return it != equipements_.end() ? it->get() : nullptr;
}

Equipement* ParcInformatique::rechercherParNumeroSerie(const std::string& sn) const {
    const auto it = std::find_if(equipements_.begin(), equipements_.end(),
                                 [&sn](const std::unique_ptr<Equipement>& e) {
                                     return e->getNumeroSerie() == sn;
                                 });
    return it != equipements_.end() ? it->get() : nullptr;
}

bool ParcInformatique::supprimerEquipement(int id) {
    const auto it = std::find_if(equipements_.begin(), equipements_.end(),
                                 [id](const std::unique_ptr<Equipement>& e) {
                                     return e->getId() == id;
                                 });
    if (it == equipements_.end()) {
        return false;
    }
    equipements_.erase(it); // unique_ptr -> delete -> destructeur virtuel
    return true;
}

void ParcInformatique::afficherInventaire() const {
    std::cout << "=== INVENTAIRE COMPLET DU PARC INFORMATIQUE ===\n";
    for (const auto& e : equipements_) {
        e->afficherInfos(); // liaison tardive
        std::cout << SEPARATEUR << '\n';
    }
    std::cout << DOUBLE_SEPARATEUR << '\n';
}

void ParcInformatique::afficherParEtat(EtatEquipement etat) const {
    std::cout << "=== INVENTAIRE FILTRE : " << etatToString(etat) << " ===\n";
    int compteur = 0;
    for (const auto& e : equipements_) {
        if (e->getEtat() == etat) {
            e->afficherInfos();
            std::cout << SEPARATEUR << '\n';
            ++compteur;
        }
    }
    if (compteur == 0) {
        std::cout << "(aucun equipement dans cet etat)\n";
    }
    std::cout << DOUBLE_SEPARATEUR << '\n';
}

double ParcInformatique::calculerCoutTotalAcquisition() const {
    double total = 0.0;
    for (const auto& e : equipements_) {
        total += e->getPrixAchat();
    }
    return total;
}

double ParcInformatique::calculerCoutTotalMaintenance() const {
    double total = 0.0;
    for (const auto& e : equipements_) {
        total += e->calculerCoutMaintenance(); // appel polymorphe
    }
    return total;
}

std::size_t ParcInformatique::getNbEquipements() const { return equipements_.size(); }
