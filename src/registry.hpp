#ifndef CCARGO_REGISTRY_H
#define CCARGO_REGISTRY_H

#include "core.hpp"
#include "error.hpp"
#include <unordered_map>

template<typename Key, typename Tp,
    typename MapType = std::unordered_map<Key, Tp>, // If ordering is important, you can change this to 'std::map<Key, Tp>'
    typename KeyArg = const Key&> // Not all types can/should be passed as const args so this can be set to something else if necessary
class Registry
{
public:
    Registry(const MapType& inInitElements = {}):
        mElements{inInitElements}, mInitialElements{inInitElements} {}

    constexpr Tp& operator[](const Key& key)
    { return mElements[key]; }

    constexpr Tp& operator[](const Key& key) const
    { return mElements[key]; }

    void reset()
    {
        LOCK_RMUTEX(mMutex);
        mElements = mInitialElements;
    }

    void clear()
    {
        LOCK_RMUTEX(mMutex);
        mElements.clear();
    }

    Error register(KeyArg inKey, Tp inValue)
    {
        LOCK_RMUTEX(mMutex);
        if(mElements.contains(inKey))
            { return ERR_ALREADY_EXISTS; }
        mElements[inKey] = inValue;
        return OK;
    }

    void remove(KeyArg inKey)
    {
        LOCK_RMUTEX(mMutex);
        mElements.erase(inKey);
    }

    bool has(KeyArg inKey)
    {
        LOCK_RMUTEX(mMutex);
        return mElements.contains(inKey);
    }


    Tp* get(KeyArg inKey)
    {
        LOCK_RMUTEX(mMutex);
        if(auto found_it{mElements.find(inKey)}; found_it != mElements.end())
            { return found_it->second(); }
        return ERR_NOT_FOUND;
    }

    const Tp* get(KeyArg inKey) const
    {
        LOCK_RMUTEX(mMutex);
        if(auto found_it{mElements.find(inKey)}; found_it != mElements.end())
            { return found_it->second(); }
        return ERR_NOT_FOUND;
    }

private:
    mutable RMutex mMutex{};
    MapType mInitialElements{};
    MapType mElements{};
};

#endif // CCARGO_REGISTRY_H
