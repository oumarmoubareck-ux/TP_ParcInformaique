#ifndef EQUIPEMENT_H
#define EQUIPEMENT_H

#include <string>

/// Etats possibles d'un equipement (enumeration fortement typee).
enum class EtatEquipement { EN_SERVICE, EN_MAINTENANCE, HORS_SERVICE };

/// Retourne une chaine lisible pour un etat.
std::string etatToString(EtatEquipement etat);

/// Classe de base ABSTRAITE de tous les equipements du parc.
class Equipement {
public:
    Equipement(const std::string& numeroSerie, const std::string& marque,
               const std::string& modele, int anneeAcquisition, double prixAchat);

    /// Constructeur de copie : la copie recoit un NOUVEL id unique.
    Equipement(const Equipement& autre);

    /// Affectation interdite (un id unique ne doit jamais etre copie).
    Equipement& operator=(const Equipement&) = delete;

    virtual ~Equipement();

    // --- Accesseurs (const : ils ne modifient pas l'objet) ---
    int getId() const;
    const std::string& getNumeroSerie() const;
    const std::string& getMarque() const;
    const std::string& getModele() const;
    int getAnneeAcquisition() const;
    double getPrixAchat() const;
    EtatEquipement getEtat() const;
    bool estHorsService() const;

    // --- Mutateurs avec controles de coherence (PAS de setId : invariant) ---
    /// @throws std::invalid_argument si la chaine est vide.
    /// Attention : si l'equipement est deja dans un ParcInformatique,
    /// l'unicite du numero de serie n'est plus verifiee par le parc.
    void setNumeroSerie(const std::string& numeroSerie);
    void setMarque(const std::string& marque);
    void setModele(const std::string& modele);
    /// @throws std::invalid_argument si annee < 1990.
    void setAnneeAcquisition(int annee);
    /// @throws std::invalid_argument si prix <= 0.
    void setPrixAchat(double prix);

    /// Change l'etat. Regle metier : un equipement HORS_SERVICE est reforme
    /// definitivement. @throws std::logic_error si deja HORS_SERVICE.
    void changerEtat(EtatEquipement nouvelEtat);

    // --- Interface polymorphe ---
    virtual double calculerCoutMaintenance() const = 0;
    virtual std::string getCategorie() const = 0;
    /// Affiche la partie commune (2 lignes). Les classes derivees ajoutent "Details".
    virtual void afficherInfos() const;

    // --- Statique ---
    static int getNbEquipementsActifs();
    /// Active/desactive les messages de trace du destructeur.
    static void activerTrace(bool actif);

protected:
    /// Formate un double avec un nombre fixe de decimales (sans modifier std::cout).
    static std::string formater(double valeur, int decimales);
    static int validerStrictPositif(int valeur, const char* champ);
    static double validerStrictPositif(double valeur, const char* champ);

private:
    static constexpr int ANNEE_MIN = 1990;
    static int prochainId;
    static int nbEquipementsActifs;
    static bool traceActive;

    // Ordre de declaration = ordre d'initialisation. id_ est en DERNIER :
    // si une validation echoue, aucun id n'est consomme.
    std::string numeroSerie_;
    std::string marque_;
    std::string modele_;
    int anneeAcquisition_;
    double prixAchat_;
    EtatEquipement etat_;
    int id_;
};

#endif // EQUIPEMENT_H
