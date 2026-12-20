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
std::vector<Sensor> HashStorage::getAll() const
{
    std::vector<Sensor> result;

    for (const auto& pair : sensors)
    {
        result.push_back(pair.second);
    }

    return result;
}