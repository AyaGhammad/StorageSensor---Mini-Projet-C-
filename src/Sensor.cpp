#include "Sensor.h"
#include <stdexcept>

Sensor::Sensor(int id,
               const std::string& name,
               const std::string& location,
               const std::string& type,
               double mesure,
               std::int64_t timestamp,
               bool active)
    : id(id),
      name(name),
      location(location),
      type(type),
      mesure(mesure),
      timestamp(timestamp),
      active(active)
{
    if (id <= 0)
        throw std::invalid_argument("ID doit etre positif");

    if (name.empty())
        throw std::invalid_argument("Le nom est obligatoire");

    if (location.empty())
        throw std::invalid_argument("La localisation est obligatoire");

    if (type.empty())
        throw std::invalid_argument("Le type est obligatoire");
}

int Sensor::getId() const {
    return id;
}

std::string Sensor::getName() const {
    return name;
}

std::string Sensor::getLocation() const {
    return location;
}

std::string Sensor::getType() const {
    return type;
}

double Sensor::getMesure() const {
    return mesure;
}

std::int64_t Sensor::getTimestamp() const {
    return timestamp;
}

bool Sensor::isActive() const {
    return active;
}

void Sensor::setMesure(double value) {
    mesure = value;
}

void Sensor::setActive(bool value) {
    active = value;
}