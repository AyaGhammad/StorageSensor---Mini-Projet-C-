#include <iostream>
#include <cmath>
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

void testerClear(StorageType type, const std::string& nomStrategie) {
    std::cout << "\n====================================\n";
    std::cout << "TEST F10 : " << nomStrategie << '\n';
    std::cout << "====================================\n";

    StorageManager manager(type);

    // 1. Ajouter cinq capteurs
    manager.addSensor(Sensor(1, "S1", "Salle A", "Temperature", 25.0, true));
    manager.addSensor(Sensor(2, "S2", "Salle B", "Humidity", 60.0, false));
    manager.addSensor(Sensor(3, "S3", "Salle A", "Temperature", 22.0, true));
    manager.addSensor(Sensor(4, "S4", "Salle C", "Pressure", 1013.0, true));
    manager.addSensor(Sensor(5, "S5", "Salle B", "Humidity", 20.0, false));

    verifier(manager.getAll().size() == 5,
             "Les cinq capteurs sont presents.");

    verifier(manager.getStatistics().totalSensors == 5,
             "Le nombre total avant clear est egal a 5.");

    // 2. Vider le stockage
    manager.clearStorage();

    // 3. Vérifier que tous les capteurs ont disparu
    verifier(manager.getAll().empty(),
             "Le stockage est vide apres clear.");

    verifier(manager.findSensor(1) == nullptr,
             "L'ancien capteur 1 est introuvable.");

    verifier(manager.getByType("Temperature").empty(),
             "Aucun capteur Temperature ne reste.");

    // 4. Vérifier les statistiques
    Statistics stats = manager.getStatistics();

    verifier(stats.totalSensors == 0,
             "Le nombre total est revenu a zero.");

    verifier(stats.activeSensors == 0,
             "Le nombre de capteurs actifs est revenu a zero.");

    verifier(stats.inactiveSensors == 0,
             "Le nombre de capteurs inactifs est revenu a zero.");

    verifier(std::abs(stats.averageMeasurement) < 0.0001,
             "La moyenne est revenue a zero.");

    // 5. Vérifier qu'on peut réutiliser le stockage
    manager.addSensor(
        Sensor(10, "Nouveau", "Salle D", "Temperature", 30.0, true)
    );

    verifier(manager.getAll().size() == 1,
             "On peut ajouter un nouveau capteur apres clear.");

    verifier(manager.findSensor(10) != nullptr,
             "Le nouveau capteur est bien retrouve.");

    std::cout << "\nTous les tests F10 sont reussis pour "
              << nomStrategie << " !\n";
}

int main() {
    try {
        testerClear(StorageType::Map, "MapStorage");
        testerClear(StorageType::Hash, "HashStorage");

        std::cout << "\n====================================\n";
        std::cout << "TOUS LES TESTS F10 SONT REUSSIS !\n";
        std::cout << "====================================\n";
    }
    catch (const std::exception& e) {
        std::cerr << "\n" << e.what() << '\n';
        return 1;
    }

    return 0;
}