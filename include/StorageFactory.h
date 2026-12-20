#ifndef STORAGEFACTORY_H
#define STORAGEFACTORY_H

#include <memory>
#include "IStorage.h"

enum class StorageType
{
    Map,
    Hash
};

class StorageFactory
{
public:
    static std::unique_ptr<IStorage> create(StorageType type);
};

#endif
