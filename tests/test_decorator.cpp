#include "StorageDecorator.h"
#include "MapStorage.h"

#include <iostream>
#include <memory>

int main()
{
    StorageDecorator storage(std::make_unique<MapStorage>());

    Sensor sensor(
        1, "Temperature", "Laboratoire",
        "Thermique", 24.5,17000000, true
    );

    if (!storage.add(sensor))
        return 1;

    Sensor* found = storage.find(1);

    if (found == nullptr || found->getId() != 1)
        return 2;

    auto sensors = storage.getAll();

    if (sensors.size() != 1)
        return 3;

    if (!storage.remove(1))
        return 4;

    if (storage.find(1) != nullptr)
        return 5;

    const StorageMetrics& metrics = storage.getMetrics();

    if (metrics.addCalls != 1 ||
        metrics.findCalls != 2 ||
        metrics.getAllCalls != 1 ||
        metrics.removeCalls != 1 ||
        metrics.totalCalls != 5)
    {
        std::cerr << "Erreur dans les compteurs du Decorator.\n";
        return 6;
    }

    std::cout << "Tous les tests du StorageDecorator sont reussis !\n";

    return 0;
}