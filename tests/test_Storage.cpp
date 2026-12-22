
#include "Sensor.h"
#include "StorageFactory.h"
#include "StorageManager.h"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

void check(bool condition, const std::string &message)
{
    if (!condition)
    {
        throw std::runtime_error(message);
    }
}

// T01 : insertion et recherche
void testInsertionAndSearch(StorageType type)
{
    auto storage = StorageFactory::create(type);

    Sensor sensor(
        1,
        "Temperature",
        "Laboratoire",
        "Thermique",
        24.5, 17000000,
        true);

    // Insérer le capteur
    check(storage->add(sensor),
          "L'insertion du capteur a echoue.");

    // Rechercher le capteur
    Sensor *found = storage->find(1);

    check(found != nullptr,
          "Le capteur insere est introuvable.");

    check(found->getId() == 1,
          "L'identifiant du capteur est incorrect.");

    check(found->getName() == "Temperature",
          "Le nom du capteur est incorrect.");
}

// T02 : refuser les identifiants dupliques
void testDuplicateInsertion(StorageType type)
{
    auto storage = StorageFactory::create(type);

    Sensor first(
        1, "Temperature", "Laboratoire",
        "Thermique", 24.5, 17000000, true);

    Sensor second(
        1, "Humidite", "Salle 2",
        "Hygrometrique", 60.0, 17000000, true);

    check(storage->add(first),
          "La premiere insertion a echoue.");

    // Même identifiant : l'insertion doit être refusée
    check(!storage->add(second),
          "Un identifiant duplique a ete accepte.");

    // Vérifier que le premier capteur est toujours présent
    Sensor *found = storage->find(1);

    check(found != nullptr,
          "Le premier capteur a disparu.");

    check(found->getName() == "Temperature",
          "Le premier capteur a ete remplace.");
}

// T03 : modification et suppression
void testModifyAndDelete(StorageType type)
{
    auto storage = StorageFactory::create(type);

    Sensor original(
        1, "Temperature", "Laboratoire",
        "Thermique", 24.5, 17000000, true);

    check(storage->add(original),
          "Insertion initiale echouee.");

    Sensor updated(
        1, "Temperature Modifiee", "Salle 2",
        "Thermique", 30.0, 17000000, false);

    // Modifier le capteur
    check(storage->modify(1, updated),
          "La modification a echoue.");

    Sensor *found = storage->find(1);

    check(found != nullptr,
          "Capteur introuvable apres modification.");

    check(found->getName() == "Temperature Modifiee",
          "Le nom n'a pas ete modifie.");

    check(found->getMesure() == 30.0,
          "La mesure n'a pas ete modifiee.");

    check(found->isActive() == false,
          "L'etat du capteur n'a pas ete modifie.");

    // Supprimer le capteur
    check(storage->remove(1),
          "La suppression a echoue.");

    check(storage->find(1) == nullptr,
          "Le capteur existe encore apres suppression.");
}

// T04 : rechercher un identifiant inexistant
void testMissingSensor(StorageType type)
{
    auto storage = StorageFactory::create(type);

    Sensor *found = storage->find(999);

    check(found == nullptr,
          "Un capteur inexistant a ete trouve.");

    // Supprimer un identifiant inexistant
    check(!storage->remove(999),
          "La suppression d'un capteur inexistant a reussi.");

    // Modifier un identifiant inexistant
    Sensor updated(
        999, "Inexistant", "Laboratoire",
        "Thermique", 20.0, 17000000, true);

    check(!storage->modify(999, updated),
          "La modification d'un capteur inexistant a reussi.");
}

void testRangeSearch(StorageType type)
{
    auto storage = StorageFactory::create(type);

    // Insérer 10 capteurs : IDs de 1 à 10
    for (int i = 1; i <= 10; i++)
    {
        Sensor sensor(
            i,
            "Capteur" + std::to_string(i),
            "Laboratoire",
            "Thermique",
            20.0 + i, 17000000,
            true);

        check(storage->add(sensor),
              "Erreur pendant l'insertion.");
    }

    // Cas 1 : intervalle normal [3, 7]
    auto result = storage->getByRange(3, 7);

    check(result.size() == 5,
          "Erreur dans l'intervalle normal.");

    // Cas 2 : bornes égales [5, 5]
    result = storage->getByRange(5, 5);

    check(result.size() == 1,
          "Erreur avec des bornes egales.");

    check(result[0].getId() == 5,
          "Mauvais capteur retourne.");

    // Cas 3 : intervalle sans résultat [20, 30]
    result = storage->getByRange(20, 30);

    check(result.empty(),
          "L'intervalle vide devrait retourner un resultat vide.");

    // Cas 4 : intervalle inversé [8, 3]
    result = storage->getByRange(8, 3);

    check(result.empty(),
          "L'intervalle inverse devrait etre vide.");
}

void testFiltersAndStatistics(StorageType type)
{
    auto storage = StorageFactory::create(type);

    // Ajouter quatre capteurs
    storage->add(Sensor(
        1, "Capteur1", "Laboratoire",
        "Thermique", 20.0, 17000000, true));

    storage->add(Sensor(
        2, "Capteur2", "Laboratoire",
        "Thermique", 25.0, 17000000, false));

    storage->add(Sensor(
        3, "Capteur3", "Salle 2",
        "Humidite", 60.0, 17000000, true));

    storage->add(Sensor(
        4, "Capteur4", "Salle 2",
        "Thermique", 22.0, 17000000, false));

    // Filtre par type
    auto byType = storage->getByType("Thermique");

    check(byType.size() == 3,
          "Erreur dans le filtre par type.");

    // Filtre par état actif
    auto active = storage->getByStatus(true);

    check(active.size() == 2,
          "Erreur dans le filtre des capteurs actifs.");

    // Filtre par localisation
    auto byLocation = storage->getByLocation("Laboratoire");

    check(byLocation.size() == 2,
          "Erreur dans le filtre par localisation.");

    // Statistiques
    Statistics stats = storage->getStatistics();

    // Vérifier le nombre total de capteurs
    check(stats.totalSensors == 4,
          "Nombre total de capteurs incorrect.");

    check(stats.activeSensors == 2,
          "Nombre de capteurs actifs incorrect.");

    check(stats.inactiveSensors == 2,
          "Nombre de capteurs inactifs incorrect.");
}

void testStrategySwitch()
{
    // Commencer avec MapStorage
    StorageManager manager(StorageType::Map);

    // Ajouter trois capteurs
    check(manager.addSensor(Sensor(
              1, "Temperature", "Laboratoire",
              "Thermique", 24.5, 17000000, true)),
          "Insertion du capteur 1 echouee.");

    check(manager.addSensor(Sensor(
              2, "Humidite", "Salle 2",
              "Hygrometrique", 60.0, 17000000, true)),
          "Insertion du capteur 2 echouee.");

    check(manager.addSensor(Sensor(
              3, "Pression", "Salle 3",
              "Barometrique", 1000.0, 17000000, false)),
          "Insertion du capteur 3 echouee.");

    check(manager.getAll().size() == 3,
          "Le stockage initial ne contient pas 3 capteurs.");

    // Passer de MapStorage à HashStorage
    check(manager.switchStorage(StorageType::Hash),
          "Le passage de Map vers Hash a echoue.");

    // Vérifier que les trois capteurs sont conservés
    check(manager.getAll().size() == 3,
          "Perte de donnees apres le passage vers Hash.");

    check(manager.findSensor(1) != nullptr,
          "Capteur 1 perdu apres le changement.");

    check(manager.findSensor(2) != nullptr,
          "Capteur 2 perdu apres le changement.");

    check(manager.findSensor(3) != nullptr,
          "Capteur 3 perdu apres le changement.");

    // Ajouter un quatrième capteur dans HashStorage
    check(manager.addSensor(Sensor(
              4, "Luminosite", "Bureau",
              "Optique", 450.0, 17000000, true)),
          "Insertion apres changement echouee.");

    check(manager.getAll().size() == 4,
          "Le nouveau stockage ne contient pas 4 capteurs.");

    // Revenir à MapStorage
    check(manager.switchStorage(StorageType::Map),
          "Le passage de Hash vers Map a echoue.");

    // Vérifier que les quatre capteurs sont toujours présents
    check(manager.getAll().size() == 4,
          "Perte de donnees apres le retour vers Map.");

    for (int id = 1; id <= 4; id++)
    {
        check(manager.findSensor(id) != nullptr,
              "Un capteur a disparu apres le changement.");
    }
}

void testExceptionHandling()
{
    int exceptionsCaught = 0;

    // Test 1 : identifiant négatif
    try
    {
        Sensor invalid(
            -1, "Temperature", "Laboratoire",
            "Thermique", 24.5,17000000, true
        );
    }
    catch (const std::invalid_argument&)
    {
        exceptionsCaught++;
    }

    // Test 2 : nom vide
    try
    {
        Sensor invalid(
            2, "", "Laboratoire",
            "Thermique", 24.5,17000000, true
        );
    }
    catch (const std::invalid_argument&)
    {
        exceptionsCaught++;
    }

    // Test 3 : localisation vide
    try
    {
        Sensor invalid(
            3, "Temperature", "",
            "Thermique", 24.5,17000000, true
        );
    }
    catch (const std::invalid_argument&)
    {
        exceptionsCaught++;
    }

    // Test 4 : type vide
    try
    {
        Sensor invalid(
            4, "Temperature", "Laboratoire",
            "", 24.5,17000000, true
        );
    }
    catch (const std::invalid_argument&)
    {
        exceptionsCaught++;
    }

    check(exceptionsCaught == 4,
          "Certaines donnees invalides n'ont pas declenche d'exception.");
}


int main()
{
    try
    {
        std::cout << "===== TESTS MAP STORAGE =====\n";

        testInsertionAndSearch(StorageType::Map);
        std::cout << "T01 : OK\n";

        testDuplicateInsertion(StorageType::Map);
        std::cout << "T02 : OK\n";

        std::cout << "\n===== TESTS HASH STORAGE =====\n";

        testInsertionAndSearch(StorageType::Hash);
        std::cout << "T01 : OK\n";

        testDuplicateInsertion(StorageType::Hash);
        std::cout << "T02 : OK\n";

        std::cout << "\nTous les tests sont reussis !\n";
    }
    catch (const std::exception &e)
    {
        std::cerr << "\nECHEC : " << e.what() << '\n';
        return 1;
    }
    testModifyAndDelete(StorageType::Map);
    std::cout << "T03 : OK\n";

    testMissingSensor(StorageType::Map);
    std::cout << "T04 : OK\n";
    testModifyAndDelete(StorageType::Hash);
    std::cout << "T03 : OK\n";

    testMissingSensor(StorageType::Hash);
    std::cout << "T04 : OK\n";

    testRangeSearch(StorageType::Map);
    std::cout << "T05 : OK\n";
    testRangeSearch(StorageType::Hash);
    std::cout << "T05 : OK\n";

    testFiltersAndStatistics(StorageType::Map);
    std::cout << "T06 : OK\n";
    testFiltersAndStatistics(StorageType::Hash);
    std::cout << "T06 : OK\n";
    testStrategySwitch();
    std::cout << "T07 : OK\n";
    testExceptionHandling();
std::cout << "T08 : OK\n";
    return 0;
}
