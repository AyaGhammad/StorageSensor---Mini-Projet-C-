#include <iostream>
#include "Sensor.h"
#include "StorageManager.h"

void testStorage(StorageType type, const std::string& name)
{
    std::cout << "\n===== TEST " << name << " =====\n";

    // Création du Manager avec la stratégie choisie
    StorageManager manager(type);

    // Création d'un capteur
    Sensor s1(1, "Temperature", "Laboratoire",
              "Thermique", 24.5, true);

    // Test d'ajout
    bool added = manager.addSensor(s1);
    std::cout << "Ajout : " << added << std::endl;

    // Test de recherche
    Sensor* found = manager.findSensor(1);

    if (found != nullptr)
    {
        std::cout << "Capteur trouve : "
                  << found->getName() << std::endl;
    }
    else
    {
        std::cout << "Capteur introuvable" << std::endl;
    }

    // Test de suppression
    bool removed = manager.removeSensor(1);
    std::cout << "Suppression : " << removed << std::endl;

    // Vérification après suppression
    found = manager.findSensor(1);

    std::cout << "Recherche apres suppression : "
              << (found == nullptr) << std::endl;
}

int main()
{
    testStorage(StorageType::Map, "MAP");
    testStorage(StorageType::Hash, "HASH");

    return 0;
}