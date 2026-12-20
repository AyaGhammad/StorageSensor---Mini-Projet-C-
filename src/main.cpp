#include <iostream>
#include <vector>

#include "Sensor.h"
#include "StorageManager.h"

void testStorage(StorageType type, const std::string& name)
{
    std::cout << "\n===== TEST " << name << " =====\n";

    StorageManager manager(type);

    // Création des capteurs
    Sensor s1(1, "Temperature", "Laboratoire",
              "Thermique", 24.5, true);

    Sensor s2(2, "Humidity", "Salle 2",
              "Humidite", 60.0, true);

    Sensor s3(3, "Pressure", "Salle 3",
              "Pression", 1013.25, true);

    // Ajout des capteurs
    manager.addSensor(s1);
    manager.addSensor(s2);
    manager.addSensor(s3);

    std::cout << "Nombre de capteurs avant migration : "
              << manager.getAll().size() << std::endl;

    // Choisir la stratégie opposée
    StorageType newType =
        (type == StorageType::Map)
        ? StorageType::Hash
        : StorageType::Map;

    // Migration
    bool switched = manager.switchStorage(newType);

    std::cout << "Migration reussie : "
              << switched << std::endl;

    // Vérification après migration
    std::vector<Sensor> sensors = manager.getAll();

    std::cout << "Nombre de capteurs apres migration : "
              << sensors.size() << std::endl;

    for (const auto& sensor : sensors)
    {
        std::cout << "ID : " << sensor.getId()
                  << " | Nom : " << sensor.getName()
                  << std::endl;
    }

    // Recherche
    Sensor* found = manager.findSensor(2);

    if (found != nullptr)
    {
        std::cout << "Recherche : " << found->getName()
                  << std::endl;
    }
    else
    {
        std::cout << "Capteur introuvable !" << std::endl;
    }
}

int main()
{
    testStorage(StorageType::Map, "MAP");
    testStorage(StorageType::Hash, "HASH");

    return 0;
}