#ifndef HASHSTORAGE_H
#define HASHSTORAGE_H

#include "IStorage.h"
#include <unordered_map>
#include <vector>

class HashStorage : public IStorage
{
private:
    std::unordered_map<int, Sensor> sensors;

public:
    bool add(const Sensor& sensor) override;
    Sensor* find(int id) override;
    bool remove(int id) override;

    std::vector<Sensor> getAll() const override;

    std::vector<Sensor> getAllOrdered() const override;

    std::vector<Sensor> getByRange(int minId, int maxId) const override;
};

#endif
