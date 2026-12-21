#include <iostream>
#include "Sensor.h"
#include <chrono>
#include <cstdint>
int main()
{
    // Récupérer l'instant actuel
    auto now = std::chrono::system_clock::now();

    // Convertir cet instant en secondes Unix
    std::int64_t timestamp =
        std::chrono::duration_cast<std::chrono::seconds>(
            now.time_since_epoch())
            .count();

    // Création d'un capteur avec sa mesure et son timestamp
    Sensor sensor(
        1,
        "Capteur A",
        "Salle A",
        "Temperature",
        25.0,
        timestamp,
        true);

    // Affichage des informations du capteur
    std::cout << "===== INFORMATIONS DU CAPTEUR =====" << std::endl;

    std::cout << "ID : " << sensor.getId() << std::endl;
    std::cout << "Nom : " << sensor.getName() << std::endl;
    std::cout << "Localisation : " << sensor.getLocation() << std::endl;
    std::cout << "Type : " << sensor.getType() << std::endl;
    std::cout << "Mesure : " << sensor.getMesure() << std::endl;
    std::cout << "Timestamp : " << sensor.getTimestamp() << std::endl;
    std::cout << "Etat : " << (sensor.isActive() ? "Actif" : "Inactif") << std::endl;

    return 0;
}