#ifndef MAPSTORAGE_H
#define MAPSTORAGE_H

#include "IStorage.h"
#include <map>

class MapStorage : public IStorage{
private: 
    std::map<int,Sensor> sensors;

public:
    bool add(const Sensor& sensor)override;
    Sensor* find(int id)override;
    bool remove(int id)override;
};



#endif