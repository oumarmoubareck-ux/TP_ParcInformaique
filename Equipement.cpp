#include "Equipement.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
const std::string& validerNonVide(const std::string& valeur, const char* champ) {
    if (valeur.empty()) {
        throw std::invalid_argument(std::string(champ) + " ne doit pas etre vide");
    }
    return valeur;
}

double validerPrix(double prix) {
    if (prix <= 0.0) {
        throw std::invalid_argument("Le prix d'achat doit etre strictement positif");
    }
    return prix;
}

int validerAnnee(int annee, int anneeMin) {
    if (annee < anneeMin) {
        throw std::invalid_argument("L'annee d'acquisition doit etre >= " +
                                    std::to_string(anneeMin));
    }
    return annee;
}
} // namespace

// ---------- Membres statiques ----------
int Equipement::prochainId = 1;
int Equipement::nbEquipementsActifs = 0;
bool Equipement::traceActive = false;

std::string etatToString(EtatEquipement etat) {
    switch (etat) {
    case EtatEquipement::EN_SERVICE:     return "En service";
    case EtatEquipement::EN_MAINTENANCE: return "En maintenance";
    case EtatEquipement::HORS_SERVICE:   return "Hors service";
    }
    return "Etat inconnu";
}

// ---------- Cycle de vie ----------
Equipement::Equipement(const std::string& numeroSerie, const std::string& marque,
                       const std::string& modele, int anneeAcquisition, double prixAchat)
    : numeroSerie_(validerNonVide(numeroSerie, "Le numero de serie")),
      marque_(validerNonVide(marque, "La marque")),
      modele_(validerNonVide(modele, "Le modele")),
      anneeAcquisition_(validerAnnee(anneeAcquisition, ANNEE_MIN)),
      prixAchat_(validerPrix(prixAchat)),
      etat_(EtatEquipement::EN_SERVICE),
      id_(prochainId++) {
    ++nbEquipementsActifs;
}

Equipement::Equipement(const Equipement& autre)
    : numeroSerie_(autre.numeroSerie_),
      marque_(autre.marque_),
      modele_(autre.modele_),
      anneeAcquisition_(autre.anneeAcquisition_),
      prixAchat_(autre.prixAchat_),
      etat_(autre.etat_),
      id_(prochainId++) { // nouvel id : jamais deux objets avec le meme id
    ++nbEquipementsActifs;
}

Equipement::~Equipement() {
    --nbEquipementsActifs;
    if (traceActive) {
        std::cout << "  [trace] destruction de l'equipement #" << id_ << '\n';
    }
}

int Equipement::getNbEquipementsActifs() { return nbEquipementsActifs; }
void Equipement::activerTrace(bool actif) { traceActive = actif; }

// ---------- Accesseurs ----------
int Equipement::getId() const { return id_; }
const std::string& Equipement::getNumeroSerie() const { return numeroSerie_; }
const std::string& Equipement::getMarque() const { return marque_; }
const std::string& Equipement::getModele() const { return modele_; }
int Equipement::getAnneeAcquisition() const { return anneeAcquisition_; }
double Equipement::getPrixAchat() const { return prixAchat_; }
EtatEquipement Equipement::getEtat() const { return etat_; }
bool Equipement::estHorsService() const { return etat_ == EtatEquipement::HORS_SERVICE; }

// ---------- Mutateurs ----------
void Equipement::setNumeroSerie(const std::string& numeroSerie) {
    numeroSerie_ = validerNonVide(numeroSerie, "Le numero de serie");
}
void Equipement::setMarque(const std::string& marque) {
    marque_ = validerNonVide(marque, "La marque");
}
void Equipement::setModele(const std::string& modele) {
    modele_ = validerNonVide(modele, "Le modele");
}
void Equipement::setAnneeAcquisition(int annee) {
    anneeAcquisition_ = validerAnnee(annee, ANNEE_MIN);
}
void Equipement::setPrixAchat(double prix) { prixAchat_ = validerPrix(prix); }

void Equipement::changerEtat(EtatEquipement nouvelEtat) {
    if (etat_ == EtatEquipement::HORS_SERVICE) {
        throw std::logic_error("Equipement #" + std::to_string(id_) +
                               " hors service : reforme definitive, changement d'etat interdit");
    }
    etat_ = nouvelEtat;
}

// ---------- Affichage ----------
void Equipement::afficherInfos() const {
    std::cout << "[ID #" << id_ << "] " << getCategorie() << " | SN: " << numeroSerie_
              << " | " << marque_ << ' ' << modele_ << " (" << anneeAcquisition_ << ")\n"
              << "Etat: " << etatToString(etat_)
              << " | Prix achat: " << formater(prixAchat_, 2) << " DH"
              << " | Maintenance/an: " << formater(calculerCoutMaintenance(), 2) << " DH\n";
}

// ---------- Utilitaires proteges ----------
std::string Equipement::formater(double valeur, int decimales) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(decimales) << valeur;
    return oss.str();
}

int Equipement::validerStrictPositif(int valeur, const char* champ) {
    if (valeur <= 0) {
        throw std::invalid_argument(std::string(champ) + " doit etre strictement positif");
    }
    return valeur;
}

double Equipement::validerStrictPositif(double valeur, const char* champ) {
    if (valeur <= 0.0) {
        throw std::invalid_argument(std::string(champ) + " doit etre strictement positif");
    }
    return valeur;
}
