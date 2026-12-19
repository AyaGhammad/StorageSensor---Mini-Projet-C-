#ifndef SENSOR_H
#define SENSOR_H


#include <string>

class Sensor {
private:
    int id;
    std::string name;
    std::string location;
    std::string type;
    double mesure;
    bool active;

public:
    Sensor(int id, const std::string& name,
        const std::string& location,
        const std::string& type,
        double mesure, bool active
    );

    int getId() const;
    std::string getName() const ; 
    std::string getLocation() const;
    std::string getType() const;
    double getMesure() const;
    bool isActive() const;

    void setMesure(double value);
    void setActive(bool value);

};


#endif