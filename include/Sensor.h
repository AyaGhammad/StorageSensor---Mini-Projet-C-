#ifndef SENSOR_H
#define SENSOR_H

#include <string>
#include <cstdint>

class Sensor {
private:
    int id;
    std::string name;
    std::string location;
    std::string type;
    double mesure;
    std::int64_t timestamp;
    bool active;

public:
    Sensor(int id,
           const std::string& name,
           const std::string& location,
           const std::string& type,
           double mesure,
           std::int64_t timestamp,
           bool active);

    int getId() const;
    std::string getName() const;
    std::string getLocation() const;
    std::string getType() const;
    double getMesure() const;
    std::int64_t getTimestamp() const;
    bool isActive() const;

    void setMesure(double value);
    void setActive(bool value);
};

#endif