
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

#include "Sensor.h"
#include "StorageManager.h"

// Extraire les IDs des capteurs
std::vector<int> getIDs(const std::vector<Sensor>& sensors)
{
    std::vector<int> ids;

    for (const auto& sensor : sensors)
    {
        ids.push_back(sensor.getId());
    }

    // Trier les IDs pour comparer les résultats
    // indépendamment de l'ordre du conteneur.
    std::sort(ids.begin(), ids.end());

    return ids;
}

// Comparer le résultat obtenu avec le résultat attendu
bool verifyResult(
    const std::vector<Sensor>& result,
    std::vector<int> expectedIDs)
{
    std::vector<int> actualIDs = getIDs(result);

    std::sort(expectedIDs.begin(), expectedIDs.end());

    return actualIDs == expectedIDs;
}

// Exécuter un test et afficher son résultat
bool runTest(
    const std::string& testName,
    const std::vector<Sensor>& result,
    std::vector<int> expectedIDs)
{
    bool success = verifyResult(result, expectedIDs);

    std::cout << testName << " : "
              << (success ? "PASS" : "FAIL")
              << "\n";

    if (!success)
    {
        std::cout << "  IDs obtenus : ";

        for (int id : getIDs(result))
            std::cout << id << " ";

        std::cout << "\n  IDs attendus : ";

        for (int id : expectedIDs)
            std::cout << id << " ";

        std::cout << '\n';
    }

    return success;
}

// Tester une stratégie de stockage
bool testStorage(StorageType type, const std::string& name)
{
    std::cout << "\n====================================\n";
    std::cout << "TEST : " << name << '\n';
    std::cout << "====================================\n";

    int passed = 0;
    int total = 10;

    StorageManager manager(type);

    // Création des capteurs
    Sensor s1(1, "Capteur 1", "Salle 1",
              "Temperature", 25.0, true);

    Sensor s2(2, "Capteur 2", "Salle 2",
              "Humidity", 60.0, true);

    Sensor s3(3, "Capteur 3", "Salle 2",
              "Temperature", 22.0, false);

    Sensor s4(4, "Capteur 4", "Salle 1",
              "Pressure", 1013.0, true);

    Sensor s5(5, "Capteur 5", "Salle 3",
              "Temperature", 20.0, false);

    // Insertion des capteurs
    manager.addSensor(s1);
    manager.addSensor(s2);
    manager.addSensor(s3);
    manager.addSensor(s4);
    manager.addSensor(s5);

    std::cout << "\n--- FILTRAGE PAR TYPE ---\n";

    // T1 : type existant
    if (runTest(
        "T1 - Temperature",
        manager.getByType("Temperature"),
        {1, 3, 5}))
        ++passed;

    // T2 : type inexistant
    if (runTest(
        "T2 - Type inconnu",
        manager.getByType("Unknown"),
        {}))
        ++passed;

    // T3 : respect de la casse
    if (runTest(
        "T3 - Temperature en minuscules",
        manager.getByType("temperature"),
        {}))
        ++passed;

    std::cout << "\n--- FILTRAGE PAR ETAT ---\n";

    // T4 : capteurs actifs
    if (runTest(
        "T4 - Capteurs actifs",
        manager.getByStatus(true),
        {1, 2, 4}))
        ++passed;

    // T5 : capteurs inactifs
    if (runTest(
        "T5 - Capteurs inactifs",
        manager.getByStatus(false),
        {3, 5}))
        ++passed;

    std::cout << "\n--- FILTRAGE PAR LOCALISATION ---\n";

    // T6 : localisation existante
    if (runTest(
        "T6 - Salle 2",
        manager.getByLocation("Salle 2"),
        {2, 3}))
        ++passed;

    // T7 : localisation inexistante
    if (runTest(
        "T7 - Salle inconnue",
        manager.getByLocation("Salle inconnue"),
        {}))
        ++passed;

    // T8 : localisation avec une casse différente
    if (runTest(
        "T8 - salle 2 en minuscules",
        manager.getByLocation("salle 2"),
        {}))
        ++passed;

    std::cout << "\n--- STOCKAGE VIDE ---\n";

    StorageManager emptyManager(type);

    // T9 : filtrage par type sur stockage vide
    if (runTest(
        "T9 - Type sur stockage vide",
        emptyManager.getByType("Temperature"),
        {}))
        ++passed;

    // T10 : filtrage par etat et localisation sur stockage vide
    bool emptyStatus = runTest(
        "T10a - Etat sur stockage vide",
        emptyManager.getByStatus(true),
        {});

    bool emptyLocation = runTest(
        "T10b - Localisation sur stockage vide",
        emptyManager.getByLocation("Salle 1"),
        {});

    // Ces deux vérifications comptent comme un seul groupe
    if (emptyStatus && emptyLocation)
        ++passed;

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
    {
        std::cout << "\nTOUS LES TESTS SONT REUSSIS !\n";
        return 0;
    }

    std::cout << "\nCERTAINS TESTS ONT ECHOUE.\n";
    return 1;
}
