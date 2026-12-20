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

bool MapStorage::remove(int id){
    return sensors.erase(id)>0;
}