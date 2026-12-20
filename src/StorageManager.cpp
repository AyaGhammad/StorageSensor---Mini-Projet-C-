#include "StorageManager.h"

StorageManager::StorageManager(StorageType type)
    : storage(StorageFactory::create(type))
{
}

bool StorageManager::addSensor(const Sensor& sensor)
{
    return storage->add(sensor);
}

Sensor* StorageManager::findSensor(int id)
{
    return storage->find(id);
}

bool StorageManager::removeSensor(int id)
{
    return storage->remove(id);
}

std::vector<Sensor> StorageManager::getAll() const
{
    return storage->getAll();
}

bool StorageManager::switchStorage(StorageType type)
{
    // 1. Récupérer tous les capteurs
    std::vector<Sensor> sensors = storage->getAll();

    // 2. Créer le nouveau stockage
    auto newStorage = StorageFactory::create(type);

    // 3. Copier tous les capteurs
    for (const auto& sensor : sensors)
    {
        if (!newStorage->add(sensor))
        {
            return false;
        }
    }

    // 4. Remplacer l'ancien stockage
    storage = std::move(newStorage);

    return true;
}

std::vector<Sensor> StorageManager::getAllOrdered() const
{
    return storage->getAllOrdered();
}

std::vector<Sensor> StorageManager::getByRange(int minId, int maxId) const
{
    return storage->getByRange(minId, maxId);
}