#include <iostream>
#include "Sensor.h"
#include <stdexcept>
int main (){
    std::cout<<"Bienvenue dans SensorStorage!"<<std::endl;
    try{

        Sensor sensor(1, "Temperature", "Laboratoire",
                  "Thermique", 24.5, true);
        std::cout << "Capteur cree avec succes !" << std::endl;
        std::cout << "ID : " << sensor.getId() << std::endl;
        std::cout << "Nom : " << sensor.getName() << std::endl;
        std::cout << "Mesure : " << sensor.getMesure() << std::endl;

        sensor.setMesure(26.0);

        std::cout << "Nouvelle mesure : "
                << sensor.getMesure() << std::endl;

        Sensor invalidSensor(1, "Humidity", "Salle A",
                             "", 60.0, true);
    }

    catch(const std::invalid_argument& e){

        std::cout <<"Erreur : " <<e.what() <<std::endl;
    }

    return 0;
}