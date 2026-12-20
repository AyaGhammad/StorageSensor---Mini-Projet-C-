#include <iostream>
#include <stdexcept>

#include "Sensor.h"
#include "StorageManager.h"
#include "StorageFactory.h"

void verifier(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error("ECHEC : " + message);
    }

    std::cout << "[OK] " << message << '\n';
}

void testerModification(StorageType type, const std::string& nom) {

    std::cout << "\n========== " << nom << " ==========\n";

    StorageManager manager(type);

    // Ajouter un capteur initial
    Sensor ancien(1, "Capteur A", "Salle A",
                  "Temperature", 25.0, true);

    verifier(manager.addSensor(ancien),
             "Ajout du capteur initial.");

    // Créer les nouvelles informations
    Sensor nouveau(1, "Capteur B", "Salle B",
                   "Humidity", 60.0, false);

    // TEST 1 : modification normale
    verifier(manager.modifySensor(1, nouveau),
             "Modification d'un capteur existant.");

    Sensor* resultat = manager.findSensor(1);

    verifier(resultat != nullptr,
             "Le capteur modifie existe toujours.");

    verifier(resultat->getName() == "Capteur B",
             "Le nom a ete modifie.");

    verifier(resultat->getLocation() == "Salle B",
             "La localisation a ete modifiee.");

    verifier(resultat->getType() == "Humidity",
             "Le type a ete modifie.");

    verifier(resultat->getMesure() == 60.0,
             "La mesure a ete modifiee.");

    verifier(resultat->isActive() == false,
             "Le statut a ete modifie.");

    // TEST 2 : ID inexistant
    Sensor inconnu(99, "Inconnu", "Salle C",
                   "Pressure", 1000.0, true);

    verifier(!manager.modifySensor(99, inconnu),
             "Modification d'un ID inexistant refusee.");

    // TEST 3 : tentative de changement d'ID
    Sensor mauvaisId(2, "Mauvais ID", "Salle D",
                     "Temperature", 30.0, true);

    verifier(!manager.modifySensor(1, mauvaisId),
             "Tentative de changement d'ID refusee.");

    // TEST 4 : vérifier que le capteur n'a pas été corrompu
    resultat = manager.findSensor(1);

    verifier(resultat != nullptr &&
             resultat->getName() == "Capteur B" &&
             resultat->getId() == 1,
             "Les donnees restent coherentes apres les refus.");

    std::cout << "\nTous les tests sont reussis pour "
              << nom << " !\n";
}

int main() {

    try {
        testerModification(StorageType::Map, "MapStorage");
        testerModification(StorageType::Hash, "HashStorage");

        std::cout << "\nTOUS LES TESTS F03 SONT REUSSIS !\n";
    }
    catch (const std::exception& e) {
        std::cerr << "\n" << e.what() << '\n';
        return 1;
    }

    return 0;
}