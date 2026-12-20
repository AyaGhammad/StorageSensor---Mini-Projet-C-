#ifndef ISTORAGE_H
#define ISTORAGE_H

#include <vector>
#include "Sensor.h"

class IStorage{
public:

    virtual bool add(const Sensor& sensor)=0;
    virtual Sensor* find(int id)=0;
    virtual bool remove(int id)=0;
    virtual std::vector<Sensor> getAll()const =0;
    virtual std::vector<Sensor> getAllOrdered() const = 0;
    virtual std::vector<Sensor> getByRange(int minId, int maxId) const = 0;
    
    virtual ~IStorage()=default;

};


#endif