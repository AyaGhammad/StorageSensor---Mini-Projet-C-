#include "StorageManager.h"

StorageManager::StorageManager(StorageType type)
    : storage(StorageFactory::create(type))
{
}

bool StorageManager::addSensor(const Sensor &sensor)
{
    return storage->add(sensor);
}

Sensor *StorageManager::findSensor(int id)
{
    return storage->find(id);
}

bool StorageManager::modifySensor(int id, const Sensor& updatedSensor) {
    return storage->modify(id, updatedSensor);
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
    for (const auto &sensor : sensors)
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

std::vector<Sensor> StorageManager::getByType(
    const std::string &type) const
{
    return storage->getByType(type);
}

std::vector<Sensor> StorageManager::getByStatus(
    bool active) const
{
    return storage->getByStatus(active);
}

std::vector<Sensor> StorageManager::getByLocation(
    const std::string &location) const
{
    return storage->getByLocation(location);
}

Statistics StorageManager::getStatistics() const
{
    return storage->getStatistics();
}

void StorageManager::clearStorage()
{
    storage->clear();
}