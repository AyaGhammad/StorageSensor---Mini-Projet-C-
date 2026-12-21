#ifndef HASHSTORAGE_H
#define HASHSTORAGE_H

#include "IStorage.h"
#include <unordered_map>
#include <vector>
#include <cstddef>

class HashStorage : public IStorage
{
private:
    std::unordered_map<int, Sensor> sensors;

public:
    bool add(const Sensor &sensor) override;
    Sensor *find(int id) override;
    bool modify(int id, const Sensor& updatedSensor) override;
    bool remove(int id) override;

    std::vector<Sensor> getAll() const override;

    std::vector<Sensor> getAllOrdered() const override;

    std::vector<Sensor> getByRange(int minId, int maxId) const override;

    std::vector<Sensor> getByType(
        const std::string &type) const override;

    std::vector<Sensor> getByStatus(
        bool active) const override;

    std::vector<Sensor> getByLocation(
        const std::string &location) const override;
    
    Statistics getStatistics() const override;

    void clear() override;

    void reserve(std::size_t count);
};

#endif
