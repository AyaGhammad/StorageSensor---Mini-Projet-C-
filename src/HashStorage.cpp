#include "HashStorage.h"

#include <algorithm>

bool HashStorage::add(const Sensor &sensor)
{
    auto result = sensors.emplace(sensor.getId(), sensor);
    return result.second;
}

Sensor *HashStorage::find(int id)
{
    auto it = sensors.find(id);
    if (it == sensors.end())
    {
        return nullptr;
    }
    return &(it->second);
}

bool HashStorage::modify(int id, const Sensor &updatedSensor)
{

    if (updatedSensor.getId() != id)
    {
        return false;
    }

    auto it = sensors.find(id);

    if (it == sensors.end())
    {
        return false;
    }

    it->second = updatedSensor;

    return true;
}

bool HashStorage::remove(int id)
{
    return sensors.erase(id) > 0;
}
std::vector<Sensor> HashStorage::getAll() const
{
    std::vector<Sensor> result;

    for (const auto &pair : sensors)
    {
        result.push_back(pair.second);
    }

    return result;
}

std::vector<Sensor> HashStorage::getAllOrdered() const
{
    // 1. Récupérer tous les capteurs
    std::vector<Sensor> result = getAll();

    // 2. Trier les capteurs par identifiant croissant
    std::sort(
        result.begin(),
        result.end(),
        [](const Sensor &a, const Sensor &b)
        {
            return a.getId() < b.getId();
        });

    return result;
}

std::vector<Sensor> HashStorage::getByRange(int minId, int maxId) const
{
    std::vector<Sensor> result;

    if (minId > maxId)
    {
        return result;
    }

    // Parcourir tous les capteurs
    for (const auto &pair : sensors)
    {
        int id = pair.first;

        if (id >= minId && id <= maxId)
        {
            result.push_back(pair.second);
        }
    }

    // Trier les résultats par identifiant croissant
    std::sort(
        result.begin(),
        result.end(),
        [](const Sensor &a, const Sensor &b)
        {
            return a.getId() < b.getId();
        });

    return result;
}

std::vector<Sensor> HashStorage::getByType(
    const std::string &type) const
{
    std::vector<Sensor> result;

    for (const auto &pair : sensors)
    {
        if (pair.second.getType() == type)
        {
            result.push_back(pair.second);
        }
    }

    return result;
}

std::vector<Sensor> HashStorage::getByStatus(
    bool active) const
{
    std::vector<Sensor> result;

    for (const auto &pair : sensors)
    {
        if (pair.second.isActive() == active)
        {
            result.push_back(pair.second);
        }
    }

    return result;
}

std::vector<Sensor> HashStorage::getByLocation(
    const std::string &location) const
{
    std::vector<Sensor> result;

    for (const auto &pair : sensors)
    {
        if (pair.second.getLocation() == location)
        {
            result.push_back(pair.second);
        }
    }

    return result;
}

Statistics HashStorage::getStatistics() const
{
    Statistics stats;

    stats.totalSensors = sensors.size();

    double sum = 0.0;

    for (const auto &pair : sensors)
    {
        const Sensor &sensor = pair.second;

        if (sensor.isActive())
        {
            stats.activeSensors++;
        }
        else
        {
            stats.inactiveSensors++;
        }

        sum += sensor.getMesure();
    }

    if (!sensors.empty())
    {
        stats.averageMeasurement =
            sum / stats.totalSensors;
    }

    return stats;
}

void HashStorage::clear()
{
    sensors.clear();
}

void HashStorage::reserve(std::size_t count)
{
    sensors.reserve(count);
}