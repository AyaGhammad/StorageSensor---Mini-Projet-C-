#include "MapStorage.h"

bool MapStorage::add(const Sensor& sensor){
    auto result = sensors.emplace(sensor.getId(), sensor);
    return result.second;
}

Sensor* MapStorage::find(int id){
    auto pt =sensors.find(id);
    if(pt != sensors.end()){
        return &pt->second;
    } 
    return nullptr;
}

bool MapStorage::modify(int id, const Sensor& updatedSensor) {

    // Vérifier que l'ID reste identique
    if (updatedSensor.getId() != id) {
        return false;
    }

    // Chercher le capteur
    auto it = sensors.find(id);

    // Vérifier son existence
    if (it == sensors.end()) {
        return false;
    }

    // Remplacer l'ancien capteur
    it->second = updatedSensor;

    return true;
}

bool MapStorage::remove(int id){
    return sensors.erase(id)>0;
}

std::vector<Sensor> MapStorage::getAll() const
{
    std::vector<Sensor> result;

    for (const auto& pair : sensors)
    {
        result.push_back(pair.second);
    }

    return result;
}
std::vector<Sensor> MapStorage::getAllOrdered() const
{
    std::vector<Sensor> result;

    for (const auto& pair : sensors)
    {
        result.push_back(pair.second);
    }

    return result;
}

std::vector<Sensor> MapStorage::getByRange(int minId, int maxId) const
{
    std::vector<Sensor> result;

    // Intervalle invalide
    if (minId > maxId)
    {
        return result;
    }

    // Commencer directement à la première clé >= minId
    auto it = sensors.lower_bound(minId);

    // Parcourir jusqu'à maxId inclus
    while (it != sensors.end() && it->first <= maxId)
    {
        result.push_back(it->second);
        ++it;
    }

    return result;
}

std::vector<Sensor> MapStorage::getByType(
    const std::string& type) const
{
    std::vector<Sensor> result;

    for (const auto& pair : sensors)
    {
        if (pair.second.getType() == type)
        {
            result.push_back(pair.second);
        }
    }

    return result;
}

std::vector<Sensor> MapStorage::getByStatus(
    bool active) const
{
    std::vector<Sensor> result;

    for (const auto& pair : sensors)
    {
        if (pair.second.isActive() == active)
        {
            result.push_back(pair.second);
        }
    }

    return result;
}
std::vector<Sensor> MapStorage::getByLocation(
    const std::string& location) const
{
    std::vector<Sensor> result;

    for (const auto& pair : sensors)
    {
        if (pair.second.getLocation() == location)
        {
            result.push_back(pair.second);
        }
    }

    return result;
}

Statistics MapStorage::getStatistics() const
{
    Statistics stats;

    stats.totalSensors = sensors.size();

    double sum = 0.0;

    for (const auto& pair : sensors)
    {
        const Sensor& sensor = pair.second;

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

void MapStorage::clear()
{
    sensors.clear();
}