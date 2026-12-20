// TP4 - Gestion d'un parc informatique (C++17)
// Scenarios de test des parties 2, 3, 4 puis scenario complet de la partie 6.

#include "EquipementReseau.h"
#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"

#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace {

void titre(const std::string& texte) {
    std::cout << "\n############ " << texte << " ############\n";
}

// Execute une action et affiche l'exception attendue (cas limites).
template <typename F>
void tester(const std::string& description, F action) {
    try {
        action();
        std::cout << "[?] " << description << " : aucune exception (inattendu)\n";
    } catch (const std::exception& e) {
        std::cout << "[OK] " << description << " -> " << e.what() << '\n';
    }
}

// ---------- Partie 2 : etats et regles metier ----------
void testEtats() {
    titre("TESTS COMPLEMENTAIRES - Partie 2 : etats et regles metier");
    Serveur s1("TEST-001", "Dell", "PowerEdge R640", 2022, 40000.0, 16, 4.0, false);
    Serveur s2("TEST-002", "HPE", "ProLiant DL360", 2023, 52000.0, 24, 6.0, true);
    s1.afficherInfos();
    s2.afficherInfos();

    s1.changerEtat(EtatEquipement::EN_MAINTENANCE);
    std::cout << "s1 -> " << etatToString(s1.getEtat()) << '\n';
    s1.changerEtat(EtatEquipement::HORS_SERVICE);
    std::cout << "s1 -> " << etatToString(s1.getEtat()) << '\n';
    tester("Remise en service d'un equipement hors service",
           [&s1] { s1.changerEtat(EtatEquipement::EN_SERVICE); });
    tester("Passage en maintenance d'un equipement hors service",
           [&s1] { s1.changerEtat(EtatEquipement::EN_MAINTENANCE); });

    tester("Prix negatif", [] { Serveur("X", "A", "B", 2020, -5.0, 8, 1.0, false); });
    tester("Numero de serie vide", [] { Serveur("", "A", "B", 2020, 100.0, 8, 1.0, false); });
    tester("Annee < 1990", [] { Serveur("Y", "A", "B", 1985, 100.0, 8, 1.0, false); });
}

// ---------- Partie 3 : compteur d'instances et destructeur ----------
void testCompteur() {
    titre("TESTS COMPLEMENTAIRES - Partie 3 : compteur d'instances et cycle de vie");
    std::cout << "Avant le bloc      : " << Equipement::getNbEquipementsActifs() << '\n';
    Equipement::activerTrace(true);
    {
        Serveur sPile("PILE-001", "Dell", "R740", 2021, 45000.0, 20, 8.0, true);
        PosteTravail pPile("PILE-002", "HP", "ProDesk", 2022, 8000.0, "Windows 11", 16);
        auto reseauHeap = std::make_unique<EquipementReseau>(
            "HEAP-001", "Cisco", "SG350", 2020, 6000.0, 24, 1.0, "10.0.0.2");
        Serveur copie(sPile); // constructeur de copie : nouvel id
        std::cout << "Ids : original=#" << sPile.getId() << ", copie=#" << copie.getId()
                  << " (differents)\n";

        Equipement* brut = new PosteTravail("NEW-001", "Lenovo", "ThinkCentre", 2023,
                                            7000.0, "Ubuntu", 8);
        std::cout << "Dans le bloc       : " << Equipement::getNbEquipementsActifs() << '\n';
        delete brut; // destructeur virtuel : ~PosteTravail puis ~Equipement
        std::cout << "Apres delete brut  : " << Equipement::getNbEquipementsActifs() << '\n';
        std::cout << "--- sortie du bloc (destruction automatique) ---\n";
    }
    Equipement::activerTrace(false);
    std::cout << "Apres le bloc      : " << Equipement::getNbEquipementsActifs() << '\n';
}

// ---------- Partie 4 : couts de maintenance ----------
void testMaintenance() {
    titre("TESTS COMPLEMENTAIRES - Partie 4 : couts de maintenance");
    PosteTravail p16("M-P16", "HP", "EliteBook", 2023, 10000.0, "Windows 11", 16);
    PosteTravail p64("M-P64", "Dell", "Precision", 2024, 10000.0, "Ubuntu", 64);
    Serveur s8("M-S8", "Dell", "R250", 2022, 50000.0, 8, 4.0, false);
    Serveur s32("M-S32", "HPE", "DL380", 2023, 50000.0, 32, 8.0, true);
    EquipementReseau r1("M-R1", "TP-Link", "SG3428", 2021, 20000.0, 24, 1.0, "192.168.1.2");
    EquipementReseau r10("M-R10", "Cisco", "C9200", 2022, 20000.0, 48, 10.0, "192.168.1.3");

    const Equipement* liste[] = {&p16, &p64, &s8, &s32, &r1, &r10};
    for (const Equipement* e : liste) {
        std::cout << std::left << std::setw(18) << e->getCategorie() << " "
                  << std::setw(8) << e->getNumeroSerie() << " maintenance/an = "
                  << std::fixed << std::setprecision(2) << e->calculerCoutMaintenance()
                  << " DH\n";
    }
    s32.changerEtat(EtatEquipement::HORS_SERVICE);
    std::cout << "Serveur 32 coeurs mis HORS_SERVICE -> maintenance/an = "
              << s32.calculerCoutMaintenance() << " DH\n";

    tester("RAM = 0", [] { PosteTravail("E1", "A", "B", 2020, 1.0, "OS", 0); });
    tester("Coeurs = 0", [] { Serveur("E2", "A", "B", 2020, 1.0, 0, 1.0, false); });
    tester("Debit <= 0", [] { EquipementReseau("E3", "A", "B", 2020, 1.0, 8, 0.0, "1.1.1.1"); });
    tester("IP invalide", [] { EquipementReseau("E4", "A", "B", 2020, 1.0, 8, 1.0, "300.1.1.1"); });
}

// ---------- Partie 6 : scenario complet ----------
void afficherRecapitulatif(const ParcInformatique& parc) {
    std::cout << "Nombre total d'equipements dans le parc      : " << parc.getNbEquipements() << '\n'
              << "Nombre d'equipements actifs en memoire       : "
              << Equipement::getNbEquipementsActifs() << '\n'
              << "Cout total d'acquisition du parc             : " << std::fixed
              << std::setprecision(2) << parc.calculerCoutTotalAcquisition() << " DH\n"
              << "Cout annuel global de maintenance            : "
              << parc.calculerCoutTotalMaintenance() << " DH\n";
}

void scenarioComplet() {
    titre("PARTIE 6 - Scenario complet");
    std::cout << std::fixed << std::setprecision(2);
    ParcInformatique parc;

    std::cout << "\n-- 1. Enregistrement de 6 equipements --\n";
    parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "DELL-2024-001", "Dell", "Latitude 5540", 2024, 14000.0, "Ubuntu 24.04 LTS", 64));
    parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "HP-2023-014", "HP", "EliteBook 840", 2023, 11500.0, "Windows 11 Pro", 16));
    parc.ajouterEquipement(std::make_unique<Serveur>(
        "HPE-SRV-104", "HPE", "ProLiant DL380", 2023, 65000.0, 32, 8.0, true));
    parc.ajouterEquipement(std::make_unique<Serveur>(
        "DELL-SRV-210", "Dell", "PowerEdge R250", 2022, 48000.0, 8, 4.0, false));
    parc.ajouterEquipement(std::make_unique<EquipementReseau>(
        "CSCO-SW-09", "Cisco", "Catalyst 9200", 2022, 22000.0, 48, 10.0, "192.168.10.1"));
    parc.ajouterEquipement(std::make_unique<EquipementReseau>(
        "UBNT-AP-33", "Ubiquiti", "U6 Pro", 2024, 3500.0, 2, 1.0, "192.168.10.20"));
    std::cout << parc.getNbEquipements() << " equipements enregistres.\n";

    std::cout << "\n-- 2. Rejet d'un numero de serie en double --\n";
    const bool ajoute = parc.ajouterEquipement(std::make_unique<Serveur>(
        "HPE-SRV-104", "HPE", "ProLiant DL360", 2024, 52000.0, 16, 4.0, false));
    std::cout << "Ajout d'un serveur avec SN existant : " << (ajoute ? "ACCEPTE (anormal)" : "REJETE (correct)")
              << "\nTaille du parc : " << parc.getNbEquipements() << '\n';

    std::cout << "\n-- 3. Affectation d'un utilisateur a un poste de travail --\n";
    Equipement* e = parc.rechercherParNumeroSerie("DELL-2024-001");
    if (e != nullptr) {
        const int id = e->getId();
        Equipement* parId = parc.rechercherParId(id); // recherche par identifiant
        if (auto* poste = dynamic_cast<PosteTravail*>(parId)) {
            poste->affecterUtilisateur("M. Ben Abdellah");
            std::cout << "Poste #" << id << " affecte a " << poste->getUtilisateur() << '\n';
        }
    }
    std::cout << "Recherche d'un id inexistant (9999) : "
              << (parc.rechercherParId(9999) == nullptr ? "nullptr (introuvable)" : "trouve") << '\n';

    std::cout << "\n-- 4. Changements d'etat --\n";
    Equipement* serveur = parc.rechercherParNumeroSerie("HPE-SRV-104");
    serveur->changerEtat(EtatEquipement::EN_MAINTENANCE);
    std::cout << serveur->getNumeroSerie() << " -> " << etatToString(serveur->getEtat()) << '\n';

    Equipement* reseau = parc.rechercherParNumeroSerie("CSCO-SW-09");
    std::cout << "Maintenance de " << reseau->getNumeroSerie() << " avant reforme : "
              << reseau->calculerCoutMaintenance() << " DH\n";
    reseau->changerEtat(EtatEquipement::HORS_SERVICE);
    std::cout << reseau->getNumeroSerie() << " -> " << etatToString(reseau->getEtat())
              << " | maintenance apres reforme : " << reseau->calculerCoutMaintenance() << " DH\n";
    tester("Tentative de remise en service de " + reseau->getNumeroSerie(),
           [reseau] { reseau->changerEtat(EtatEquipement::EN_SERVICE); });

    std::cout << "\n-- 5. Inventaire complet --\n";
    parc.afficherInventaire();

    std::cout << "\n-- 6. Inventaire filtre : EN_SERVICE --\n";
    parc.afficherParEtat(EtatEquipement::EN_SERVICE);

    std::cout << "\n-- 7. Recapitulatif financier --\n";
    afficherRecapitulatif(parc);

    std::cout << "\n-- 8. Suppression d'un equipement par identifiant --\n";
    const int idASupprimer = parc.rechercherParNumeroSerie("UBNT-AP-33")->getId();
    std::cout << "Suppression de l'equipement #" << idASupprimer << " : "
              << (parc.supprimerEquipement(idASupprimer) ? "OK" : "ECHEC") << '\n'
              << "Nouvelle suppression du meme id : "
              << (parc.supprimerEquipement(idASupprimer) ? "OK (anormal)" : "false (introuvable)")
              << '\n';
    afficherRecapitulatif(parc);
}

} // namespace

int main() {
    std::cout << "TP4 - Gestion d'un parc informatique (C++17)\n";
    scenarioComplet();   // Partie 6 d'abord : les identifiants commencent a #1
    testEtats();         // tests complementaires : parties 2, 3 et 4
    testCompteur();
    testMaintenance();
    std::cout << "\nFin du programme. Equipements actifs restants : "
              << Equipement::getNbEquipementsActifs() << '\n';
    return 0;
}
