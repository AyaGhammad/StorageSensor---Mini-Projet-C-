#ifndef ISTORAGE_H
#define ISTORAGE_H

#include <vector>
#include <string>
#include "Sensor.h"
#include "Statistics.h"
class IStorage
{
public:
    virtual bool add(const Sensor &sensor) = 0;
    virtual Sensor *find(int id) = 0;
    virtual bool modify(int id, const Sensor& updatedSensor) = 0;
    virtual bool remove(int id) = 0;
    virtual std::vector<Sensor> getAll() const = 0;
    virtual std::vector<Sensor> getAllOrdered() const = 0;
    virtual std::vector<Sensor> getByRange(int minId, int maxId) const = 0;

    virtual std::vector<Sensor> getByType(
        const std::string &type) const = 0;
    virtual std::vector<Sensor> getByStatus(
        bool active) const = 0;
    virtual std::vector<Sensor> getByLocation(
        const std::string &location) const = 0;
    
    virtual Statistics getStatistics() const = 0;

    

    virtual void clear() = 0;
    virtual ~IStorage() = default;
};

#endif