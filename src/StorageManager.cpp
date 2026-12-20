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
