#include "Benchmark.h"
#include "HashStorage.h"
#include "StorageDecorator.h"

#include <memory>
#include <utility>
#include <chrono>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <random>
#include <algorithm>

std::vector<Sensor> Benchmark::generateSensors(std::size_t count)
{
    std::vector<Sensor> sensors;

    sensors.reserve(count);

    for (std::size_t i = 0; i < count; i++)
    {
        Sensor sensor(
            static_cast<int>(i + 1),
            "Capteur_" + std::to_string(i + 1),
            "Salle_A",
            "Temperature",
            20.0 + i,
            1700000000 + i,
            true);

        sensors.push_back(sensor);
    }

    return sensors;
}

double Benchmark::benchmarkInsertion(
    StorageType type,
    const std::vector<Sensor> &sensors)
{
    double totalDuration = 0.0;

    for (int i = 0; i < REPETITIONS; i++)
    {
        auto storage = StorageFactory::create(type);

        auto debut = std::chrono::steady_clock::now();

        for (const Sensor &sensor : sensors)
        {
            storage->add(sensor);
        }

        auto fin = std::chrono::steady_clock::now();

        // Vérification après le chronométrage
        std::size_t insertedCount = storage->getAll().size();

        if (insertedCount != sensors.size())
        {
            throw std::runtime_error(
                "Erreur : toutes les insertions n'ont pas reussi !");
        }

        auto duree =
            std::chrono::duration_cast<std::chrono::microseconds>(
                fin - debut)
                .count();

        totalDuration += duree;
    }

    return totalDuration / REPETITIONS;
}

void Benchmark::runInsertionBenchmark()
{
    std::vector<std::size_t> sizes = {
        1000,
        10000,
        100000,
        1000000};

    std::cout << "\n===== BENCHMARK INSERTION =====\n";

    std::cout << std::left
              << std::setw(15) << "Taille"
              << std::setw(20) << "Map (us)"
              << std::setw(20) << "Hash (us)"
              << std::setw(25) << "Hash reserve (us)"
              << '\n';

    for (std::size_t size : sizes)
    {
        // Générer les capteurs une seule fois
        auto sensors = generateSensors(size);

        // 1. Benchmark Map
        double mapTime =
            benchmarkInsertion(StorageType::Map, sensors);

        // 2. Benchmark Hash sans réservation
        double hashTime =
            benchmarkHashInsertion(sensors, false);

        // 3. Benchmark Hash avec réservation
        double hashReservedTime =
            benchmarkHashInsertion(sensors, true);

        // Afficher les résultats
        std::cout << std::left
                  << std::setw(15) << size
                  << std::setw(20) << mapTime
                  << std::setw(20) << hashTime
                  << std::setw(25) << hashReservedTime
                  << '\n';
    }
}

double Benchmark::benchmarkHashInsertion(
    const std::vector<Sensor> &sensors,
    bool useReserve)
{
    double totalDuration = 0.0;

    for (int i = 0; i < REPETITIONS; i++)
    {
        // Créer une nouvelle table pour chaque répétition
        HashStorage storage;

        // Réserver la capacité avant le chronométrage
        if (useReserve)
        {
            storage.reserve(sensors.size());
        }

        // Début du chronométrage
        auto debut = std::chrono::steady_clock::now();

        for (const Sensor &sensor : sensors)
        {
            storage.add(sensor);
        }

        // Fin du chronométrage
        auto fin = std::chrono::steady_clock::now();

        auto duree =
            std::chrono::duration_cast<std::chrono::microseconds>(
                fin - debut)
                .count();

        totalDuration += duree;

        // Vérification après le chronométrage
        if (storage.getStatistics().totalSensors != sensors.size())
        {
            throw std::runtime_error(
                "Erreur : toutes les insertions n'ont pas reussi !");
        }
    }

    return totalDuration / REPETITIONS;
}

std::vector<int> Benchmark::generateSearchIds(
    std::size_t count,
    std::size_t maxId)
{
    std::vector<int> ids;
    ids.reserve(count);

    std::mt19937 generator(42);
    std::uniform_int_distribution<int> distribution(
        1, static_cast<int>(maxId));

    for (std::size_t i = 0; i < count; i++)
    {
        ids.push_back(distribution(generator));
    }

    return ids;
}

double Benchmark::benchmarkSearch(
    StorageType type,
    const std::vector<Sensor> &sensors,
    const std::vector<int> &searchIds)
{
    // Créer le stockage
    auto storage = StorageFactory::create(type);

    // Insérer les capteurs avant le chronométrage
    for (const Sensor &sensor : sensors)
    {
        storage->add(sensor);
    }

    std::size_t foundCount = 0;
    double totalDuration = 0.0;

    // Effectuer les répétitions
    for (int i = 0; i < REPETITIONS; i++)
    {
        auto debut = std::chrono::steady_clock::now();

        for (int id : searchIds)
        {
            Sensor *result = storage->find(id);

            if (result != nullptr)
            {
                foundCount++;
            }
        }

        auto fin = std::chrono::steady_clock::now();

        auto duree =
            std::chrono::duration_cast<std::chrono::microseconds>(
                fin - debut)
                .count();

        totalDuration += duree;
    }

    // Vérifier les recherches après le chronométrage
    if (foundCount != searchIds.size() * REPETITIONS)
    {
        throw std::runtime_error(
            "Erreur : certaines recherches ont echoue !");
    }

    return totalDuration / REPETITIONS;
}

void Benchmark::runSearchBenchmark()
{
    std::vector<std::size_t> sizes = {
        1000,
        10000,
        100000,
        1000000};

    const std::size_t SEARCH_COUNT = 10000;

    std::cout << "\n===== BENCHMARK SEARCH =====\n";

    std::cout << std::left
              << std::setw(15) << "Taille"
              << std::setw(20) << "Map (us)"
              << std::setw(20) << "Hash (us)"
              << '\n';

    for (std::size_t size : sizes)
    {
        auto sensors = generateSensors(size);

        auto searchIds = generateSearchIds(
            SEARCH_COUNT,
            size);

        double mapTime = benchmarkSearch(
            StorageType::Map,
            sensors,
            searchIds);

        double hashTime = benchmarkSearch(
            StorageType::Hash,
            sensors,
            searchIds);

        std::cout << std::left
                  << std::setw(15) << size
                  << std::setw(20) << mapTime
                  << std::setw(20) << hashTime
                  << '\n';
    }
}

std::vector<int> Benchmark::generateDeletionIds(
    std::size_t count,
    std::size_t maxId)
{
    if (count > maxId)
    {
        throw std::invalid_argument(
            "Le nombre de suppressions depasse les identifiants disponibles.");
    }

    std::vector<int> ids;

    for (std::size_t i = 1; i <= maxId; i++)
    {
        ids.push_back(static_cast<int>(i));
    }

    std::mt19937 generator(42);
    std::shuffle(ids.begin(), ids.end(), generator);

    ids.resize(count);

    return ids;
}

double Benchmark::benchmarkDeletion(
    StorageType type,
    const std::vector<Sensor> &sensors,
    const std::vector<int> &deletionIds)
{
    double totalDuration = 0.0;

    for (int repetition = 0; repetition < REPETITIONS; repetition++)
    {
        // 1. Création du stockage
        auto storage = StorageFactory::create(type);

        // 2. Remplissage avant le chronométrage
        for (const Sensor &sensor : sensors)
        {
            storage->add(sensor);
        }

        // 3. Mesure des suppressions
        auto debut = std::chrono::steady_clock::now();

        std::size_t deletedCount = 0;

        for (int id : deletionIds)
        {
            if (storage->remove(id))
            {
                deletedCount++;
            }
        }

        auto fin = std::chrono::steady_clock::now();

        auto duree =
            std::chrono::duration_cast<std::chrono::microseconds>(
                fin - debut)
                .count();

        totalDuration += duree;

        // 4. Vérification après le chronométrage
        if (deletedCount != deletionIds.size())
        {
            throw std::runtime_error(
                "Erreur : certaines suppressions ont echoue !");
        }
    }

    return totalDuration / REPETITIONS;
}

void Benchmark::runDeletionBenchmark()
{
    const std::vector<std::size_t> sizes = {
        1000, 10000, 100000, 1000000};

    std::cout << "\n===== BENCHMARK DELETION =====\n";

    std::cout << std::left
              << std::setw(15) << "Taille"
              << std::setw(20) << "Map (us)"
              << std::setw(20) << "Hash (us)"
              << '\n';

    for (std::size_t size : sizes)
    {
        auto sensors = generateSensors(size);

        // Générer autant d'identifiants qu'il y a de capteurs
        auto deletionIds = generateDeletionIds(size, size);

        double mapTime = benchmarkDeletion(
            StorageType::Map, sensors, deletionIds);

        double hashTime = benchmarkDeletion(
            StorageType::Hash, sensors, deletionIds);

        std::cout << std::left
                  << std::setw(15) << size
                  << std::setw(20) << mapTime
                  << std::setw(20) << hashTime
                  << '\n';
    }
}

double Benchmark::benchmarkTraversal(
    StorageType type,
    const std::vector<Sensor> &sensors)
{
    // Préparation du stockage
    auto storage = StorageFactory::create(type);

    for (const Sensor &sensor : sensors)
    {
        storage->add(sensor);
    }

    double totalDuration = 0.0;

    for (int repetition = 0; repetition < REPETITIONS; repetition++)
    {
        auto debut = std::chrono::steady_clock::now();

        std::vector<Sensor> result = storage->getAll();

        auto fin = std::chrono::steady_clock::now();

        auto duree =
            std::chrono::duration_cast<std::chrono::microseconds>(
                fin - debut)
                .count();

        totalDuration += duree;

        if (result.size() != sensors.size())
        {
            throw std::runtime_error(
                "Erreur : certains capteurs sont manquants !");
        }
    }

    return totalDuration / REPETITIONS;
}

void Benchmark::runTraversalBenchmark()
{
    const std::vector<std::size_t> sizes = {
        1000, 10000, 100000, 1000000};

    std::cout << "\n===== BENCHMARK TRAVERSAL =====\n";

    std::cout << std::left
              << std::setw(15) << "Taille"
              << std::setw(20) << "Map (us)"
              << std::setw(20) << "Hash (us)"
              << '\n';

    for (std::size_t size : sizes)
    {
        auto sensors = generateSensors(size);

        double mapTime = benchmarkTraversal(
            StorageType::Map, sensors);

        double hashTime = benchmarkTraversal(
            StorageType::Hash, sensors);

        std::cout << std::left
                  << std::setw(15) << size
                  << std::setw(20) << mapTime
                  << std::setw(20) << hashTime
                  << '\n';
    }
}
double Benchmark::benchmarkRangeSearch(
    StorageType type,
    const std::vector<Sensor>& sensors,
    int minId,
    int maxId)
{
    // 1. Préparer le stockage
    auto storage = StorageFactory::create(type);

    for (const Sensor& sensor : sensors)
    {
        storage->add(sensor);
    }

    double totalDuration = 0.0;

    // Nombre de capteurs attendus dans l'intervalle
    std::size_t expectedCount =
        static_cast<std::size_t>(maxId - minId + 1);

    // 2. Répéter la mesure
    for (int repetition = 0; repetition < REPETITIONS; repetition++)
    {
        auto debut = std::chrono::steady_clock::now();

        std::vector<Sensor> result =
            storage->getByRange(minId, maxId);

        auto fin = std::chrono::steady_clock::now();

        // 3. Calculer la durée
        auto duree =
            std::chrono::duration_cast<std::chrono::microseconds>(
                fin - debut
            ).count();

        totalDuration += duree;

        // 4. Vérifier le résultat après le chronométrage
        if (result.size() != expectedCount)
        {
            throw std::runtime_error(
                "Erreur : resultat de recherche par intervalle incorrect !"
            );
        }

        for (const Sensor& sensor : result)
        {
            if (sensor.getId() < minId ||
                sensor.getId() > maxId)
            {
                throw std::runtime_error(
                    "Erreur : un capteur est hors de l'intervalle !"
                );
            }
        }
    }

    return totalDuration / REPETITIONS;
}
void Benchmark::runRangeSearchBenchmark()
{
    const std::vector<std::size_t> sizes = {
        1000, 10000, 100000, 1000000
    };

    std::cout << "\n===== BENCHMARK RANGE SEARCH =====\n";

    std::cout << std::left
              << std::setw(15) << "Taille"
              << std::setw(20) << "Map (us)"
              << std::setw(20) << "Hash (us)"
              << '\n';

    for (std::size_t size : sizes)
    {
        // Générer les capteurs
        auto sensors = generateSensors(size);

        // Définir l'intervalle
        int minId = static_cast<int>(size / 4);
        int maxId = static_cast<int>(size / 2);

        // Mesurer Map
        double mapTime = benchmarkRangeSearch(
            StorageType::Map,
            sensors,
            minId,
            maxId
        );

        // Mesurer Hash avec le même intervalle
        double hashTime = benchmarkRangeSearch(
            StorageType::Hash,
            sensors,
            minId,
            maxId
        );

        std::cout << std::left
                  << std::setw(15) << size
                  << std::setw(20) << mapTime
                  << std::setw(20) << hashTime
                  << '\n';
    }
}
double Benchmark::benchmarkDecoratorOverhead(
    StorageType type,
    const std::vector<Sensor>& sensors,
    const std::vector<int>& searchIds,
    bool useDecorator)
{
    double totalDuration = 0.0;

    for (int repetition = 0;
         repetition < REPETITIONS;
         repetition++)
    {
        // 1. Créer le stockage
        auto storage = StorageFactory::create(type);

        // 2. Insérer les capteurs avant le chronométrage
        for (const Sensor& sensor : sensors)
        {
            storage->add(sensor);
        }

        // 3. Ajouter le Decorator si demandé
        if (useDecorator)
        {
            storage = std::make_unique<StorageDecorator>(
                std::move(storage)
            );
        }

        // 4. Effectuer les recherches
        std::size_t foundCount = 0;

        auto debut = std::chrono::steady_clock::now();

        for (int id : searchIds)
        {
            if (storage->find(id) != nullptr)
            {
                foundCount++;
            }
        }

        auto fin = std::chrono::steady_clock::now();

        // 5. Vérifier les résultats après le chronométrage
        if (foundCount != searchIds.size())
        {
            throw std::runtime_error(
                "Erreur : certaines recherches ont echoue dans B06 !"
            );
        }

        // 6. Calculer la durée
        auto duree =
            std::chrono::duration_cast<std::chrono::microseconds>(
                fin - debut
            ).count();

        totalDuration += duree;
    }

    return totalDuration / REPETITIONS;
}

void Benchmark::runDecoratorBenchmark()
{
    const std::vector<std::size_t> sizes = {
        1000, 10000, 100000, 1000000
    };

    const std::size_t SEARCH_COUNT = 10000;

    std::cout << "\n===== BENCHMARK DECORATOR (B06) =====\n";

    std::cout << std::left
              << std::setw(15) << "Taille"
              << std::setw(20) << "Map direct (us)"
              << std::setw(20) << "Map decor (us)"
              << std::setw(20) << "Hash direct (us)"
              << std::setw(20) << "Hash decor (us)"
              << '\n';

    for (std::size_t size : sizes)
    {
        // Préparer les données
        auto sensors = generateSensors(size);

        auto searchIds = generateSearchIds(
            SEARCH_COUNT,
            size
        );

        // Map sans Decorator
        double mapDirect = benchmarkDecoratorOverhead(
            StorageType::Map,
            sensors,
            searchIds,
            false
        );

        // Map avec Decorator
        double mapDecorated = benchmarkDecoratorOverhead(
            StorageType::Map,
            sensors,
            searchIds,
            true
        );

        // Hash sans Decorator
        double hashDirect = benchmarkDecoratorOverhead(
            StorageType::Hash,
            sensors,
            searchIds,
            false
        );

        // Hash avec Decorator
        double hashDecorated = benchmarkDecoratorOverhead(
            StorageType::Hash,
            sensors,
            searchIds,
            true
        );

        // Afficher les résultats
        std::cout << std::left
                  << std::setw(15) << size
                  << std::setw(20) << mapDirect
                  << std::setw(20) << mapDecorated
                  << std::setw(20) << hashDirect
                  << std::setw(20) << hashDecorated
                  << '\n';
    }
}