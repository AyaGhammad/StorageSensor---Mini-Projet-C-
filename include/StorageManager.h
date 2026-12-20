#ifndef STORAGEMANAGER_H
#define STORAGEMANAGER_H

#include <memory>
#include <vector>
#include <string>

#include "IStorage.h"
#include "StorageFactory.h"

class StorageManager
{
private:
    std::unique_ptr<IStorage> storage;

public:
    StorageManager(StorageType type);

    bool addSensor(const Sensor &sensor);
    Sensor *findSensor(int id);
    bool modifySensor(int id, const Sensor& updatedSensor);
    bool removeSensor(int id);

    std::vector<Sensor> getAll() const;
    bool switchStorage(StorageType type);

    std::vector<Sensor> getAllOrdered() const;

    std::vector<Sensor> getByRange(int minId, int maxId) const;

    std::vector<Sensor> getByType(const std::string &type) const;

    std::vector<Sensor> getByStatus(bool active) const;

    std::vector<Sensor> getByLocation(const std::string &location) const;

    Statistics getStatistics() const;

    void clearStorage();
};

#endif
