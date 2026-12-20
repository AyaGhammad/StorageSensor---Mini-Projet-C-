#ifndef STORAGEMANAGER_H
#define STORAGEMANAGER_H

#include <memory>
#include <vector>

#include "IStorage.h"
#include "StorageFactory.h"


class StorageManager
{
private:
    std::unique_ptr<IStorage> storage;

public:
    StorageManager(StorageType type);

    bool addSensor(const Sensor& sensor);
    Sensor* findSensor(int id);
    bool removeSensor(int id);

    std::vector<Sensor> getAll() const;

    bool switchStorage(StorageType type);
};

#endif
