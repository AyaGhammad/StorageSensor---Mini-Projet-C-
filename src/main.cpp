
#include <iostream>
#include <vector>
#include <string>

#include "Sensor.h"
#include "StorageManager.h"

// Afficher les capteurs trouves
void displaySensors(const std::vector<Sensor>& sensors)
{
    if (sensors.empty())
    {
        std::cout << "Aucun capteur trouve.\n";
        return;
    }

    for (const auto& sensor : sensors)
    {
        std::cout << "ID : " << sensor.getId()
                  << " | Nom : " << sensor.getName()
                  << '\n';
    }
}

// Verifier que les identifiants correspondent au resultat attendu
bool verifyResult(
    const std::vector<Sensor>& sensors,
    const std::vector<int>& expectedIDs)
{
    if (sensors.size() != expectedIDs.size())
        return false;

    for (std::size_t i = 0; i < expectedIDs.size(); ++i)
    {
        if (sensors[i].getId() != expectedIDs[i])
            return false;
    }

    return true;
}

// Tester un intervalle
bool testRange(
    StorageManager& manager,
    int minId,
    int maxId,
    const std::vector<int>& expectedIDs)
{
    std::cout << "\nIntervalle [" << minId
              << ", " << maxId << "]\n";

    std::vector<Sensor> result =
        manager.getByRange(minId, maxId);

    displaySensors(result);

    bool success = verifyResult(result, expectedIDs);

    std::cout << "Resultat : "
              << (success ? "PASS" : "FAIL")
              << '\n';

    return success;
}

// Tester une strategie
bool testStorage(StorageType type, const std::string& name)
{
    std::cout << "\n====================================\n";
    std::cout << "TEST : " << name << '\n';
    std::cout << "====================================\n";

    StorageManager manager(type);

    // Creer les capteurs
    Sensor s1(5, "Temperature", "Lab", "Thermique", 25.0, true);
    Sensor s2(10, "Humidity", "Salle 2", "Humidite", 60.0, true);
    Sensor s3(15, "Pressure", "Salle 3", "Pression", 1013.0, false);
    Sensor s4(20, "Light", "Salle 4", "Luminosite", 500.0, true);
    Sensor s5(25, "Motion", "Salle 5", "Mouvement", 1.0, true);
    Sensor s6(30, "Gas", "Salle 6", "Gaz", 12.5, false);

    // Inserer les capteurs dans le desordre
    manager.addSensor(s4);
    manager.addSensor(s1);
    manager.addSensor(s6);
    manager.addSensor(s2);
    manager.addSensor(s5);
    manager.addSensor(s3);

    std::cout << "\n--- CAPTEURS ENREGISTRES ---\n";
    displaySensors(manager.getAllOrdered());

    int passed = 0;
    int total = 5;

    std::cout << "\n--- TESTS DE RECHERCHE PAR INTERVALLE ---\n";

    // T1 : intervalle normal
    if (testRange(manager, 10, 25, {10, 15, 20, 25}))
        ++passed;

    // T2 : intervalle avec bornes identiques
    if (testRange(manager, 15, 15, {15}))
        ++passed;

    // T3 : intervalle sans resultat
    if (testRange(manager, 1, 4, {}))
        ++passed;

    // T4 : bornes inversees
    if (testRange(manager, 25, 10, {}))
        ++passed;

    // T5 : intervalle contenant tous les capteurs
    if (testRange(manager, 5, 30, {5, 10, 15, 20, 25, 30}))
        ++passed;

    // Resultat final
    std::cout << "\n--- BILAN ---\n";
    std::cout << "Tests reussis : "
              << passed << "/" << total << '\n';

    return passed == total;
}

int main()
{
    bool mapResult = testStorage(
        StorageType::Map,
        "MAP STORAGE"
    );

    bool hashResult = testStorage(
        StorageType::Hash,
        "HASH STORAGE"
    );

    std::cout << "\n====================================\n";
    std::cout << "RESULTAT GLOBAL\n";
    std::cout << "====================================\n";

    std::cout << "MapStorage : "
              << (mapResult ? "PASS" : "FAIL") << '\n';

    std::cout << "HashStorage : "
              << (hashResult ? "PASS" : "FAIL") << '\n';

    if (mapResult && hashResult)
        std::cout << "\nTOUS LES TESTS SONT REUSSIS !\n";
    else
        std::cout << "\nCERTAINS TESTS ONT ECHOUE.\n";

    return (mapResult && hashResult) ? 0 : 1;
}
