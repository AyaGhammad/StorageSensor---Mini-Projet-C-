#ifndef MAPSTORAGE_H
#define MAPSTORAGE_H

#include "IStorage.h"
#include <map>
#include <vector>

class MapStorage : public IStorage{
private: 
    std::map<int,Sensor> sensors;

public:
    bool add(const Sensor& sensor)override;
    Sensor* find(int id)override;
    bool remove(int id)override;

    std::vector<Sensor> getAll()const override;

    std::vector<Sensor> getAllOrdered() const override;

    std::vector<Sensor> getByRange(int minId, int maxId) const override;

};



#endif