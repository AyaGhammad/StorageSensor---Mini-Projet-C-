#include <iostream>
#include "Sensor.h"
#include "MapStorage.h"
#include <memory>

int main()
{
    /*
    MapStorage storage;

    // 1. Creation de deux capteurs
    Sensor s1(1, "Temperature", "Laboratoire",
              "Thermique", 24.5, true);

    Sensor s2(2, "Humidite", "Salle A",
              "Humidite", 60.0, true);

    // 2. Tester l'ajout
    std::cout << "Ajout du capteur 1 : "
              << storage.add(s1) << std::endl;

    std::cout << "Ajout du capteur 2 : "
              << storage.add(s2) << std::endl;

    // 3. Tester un doublon
    std::cout << "Ajout du capteur 1 une deuxieme fois : "
              << storage.add(s1) << std::endl;

    // 4. Tester la recherche
    Sensor* found = storage.find(1);

    if (found != nullptr)
    {
        std::cout << "Capteur trouve : "
                  << found->getName() << std::endl;
    }
    else
    {
        std::cout << "Capteur introuvable !" << std::endl;
    }

    // 5. Rechercher un capteur inexistant
    Sensor* notFound = storage.find(99);

    if (notFound == nullptr)
    {
        std::cout << "Le capteur 99 n'existe pas." << std::endl;
    }

    // 6. Tester la suppression
    std::cout << "Suppression du capteur 1 : "
              << storage.remove(1) << std::endl;

    // 7. Verifier que le capteur a bien ete supprime
    std::cout << "Recherche apres suppression : "
              << (storage.find(1) != nullptr) << std::endl;

              */

              
   // Création d'un stockage à travers l'interface
    std::unique_ptr<IStorage> storage =
        std::make_unique<MapStorage>();

    // Création d'un capteur
    Sensor s1(1, "Temperature", "Laboratoire",
              "Thermique", 24.5, true);

    // Ajout du capteur
    std::cout << "Ajout : "
              << storage->add(s1) << std::endl;

    // Recherche du capteur
    Sensor* found = storage->find(1);

    if (found != nullptr)
    {
        std::cout << "Capteur trouve : "
                  << found->getName() << std::endl;
    }
   
    return 0;
}