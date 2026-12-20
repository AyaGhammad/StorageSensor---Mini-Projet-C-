
#include <iostream>
#include <cmath>
#include <string>

#include "Sensor.h"
#include "StorageManager.h"

bool testStatistics(
    StorageType type,
    const std::string& name)
{
    std::cout << "\n====================================\n";
    std::cout << "TEST : " << name << '\n';
    std::cout << "====================================\n";

    StorageManager manager(type);

    int passed = 0;
    const int total = 5;

    // T1 : statistiques d'un stockage vide
    Statistics emptyStats = manager.getStatistics();

    bool emptyOK =
        emptyStats.totalSensors == 0 &&
        emptyStats.activeSensors == 0 &&
        emptyStats.inactiveSensors == 0 &&
        emptyStats.averageMeasurement == 0.0;

    std::cout << "T1 - Stockage vide : "
              << (emptyOK ? "PASS" : "FAIL") << '\n';

    if (emptyOK) ++passed;

    // Insertion des capteurs
    manager.addSensor(Sensor(
        1, "Capteur 1", "Salle 1",
        "Temperature", 25.0, true));

    manager.addSensor(Sensor(
        2, "Capteur 2", "Salle 2",
        "Humidity", 60.0, true));

    manager.addSensor(Sensor(
        3, "Capteur 3", "Salle 2",
        "Temperature", 22.0, false));

    manager.addSensor(Sensor(
        4, "Capteur 4", "Salle 1",
        "Pressure", 1013.0, true));

    manager.addSensor(Sensor(
        5, "Capteur 5", "Salle 3",
        "Temperature", 20.0, false));

    Statistics stats = manager.getStatistics();

    std::cout << "\n--- STATISTIQUES ---\n";
    std::cout << "Total : "
              << stats.totalSensors << '\n';

    std::cout << "Actifs : "
              << stats.activeSensors << '\n';

    std::cout << "Inactifs : "
              << stats.inactiveSensors << '\n';

    std::cout << "Moyenne : "
              << stats.averageMeasurement << '\n';

    // T2 : nombre total
    bool totalOK = stats.totalSensors == 5;

    std::cout << "\nT2 - Total : "
              << (totalOK ? "PASS" : "FAIL") << '\n';

    if (totalOK) ++passed;

    // T3 : nombre de capteurs actifs
    bool activeOK = stats.activeSensors == 3;

    std::cout << "T3 - Actifs : "
              << (activeOK ? "PASS" : "FAIL") << '\n';

    if (activeOK) ++passed;

    // T4 : nombre de capteurs inactifs
    bool inactiveOK = stats.inactiveSensors == 2;

    std::cout << "T4 - Inactifs : "
              << (inactiveOK ? "PASS" : "FAIL") << '\n';

    if (inactiveOK) ++passed;

    // T5 : moyenne des mesures
    bool averageOK =
        std::abs(stats.averageMeasurement - 228.0) < 0.000001;

    std::cout << "T5 - Moyenne : "
              << (averageOK ? "PASS" : "FAIL") << '\n';

    if (averageOK) ++passed;

    // Vérification de cohérence
    bool consistencyOK =
        stats.totalSensors ==
        stats.activeSensors + stats.inactiveSensors;

    std::cout << "Coherence des compteurs : "
              << (consistencyOK ? "PASS" : "FAIL")
              << '\n';

    std::cout << "\nBilan : "
              << passed << "/" << total << '\n';

    return passed == total && consistencyOK;
}

int main()
{
    bool mapResult = testStatistics(
        StorageType::Map,
        "MAP STORAGE");

    bool hashResult = testStatistics(
        StorageType::Hash,
        "HASH STORAGE");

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
