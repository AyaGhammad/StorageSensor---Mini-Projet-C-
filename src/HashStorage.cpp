#include "HashStorage.h"

bool HashStorage::add(const Sensor& sensor)
{
    auto result = sensors.emplace(sensor.getId(), sensor);
    return result.second;
}

Sensor* HashStorage::find(int id)
{
    auto it = sensors.find(id);
    if (it == sensors.end())
    {
        return nullptr;
    }
    return &(it->second);
}

bool HashStorage::remove(int id)
{
    return sensors.erase(id) > 0;
}
