/* THIS SHIT DOESNT FUCKING WORK

#ifndef CCARGO_MAP_FIND_H
#define CCARGO_MAP_FIND_H

#include <unordered_map>
#include <map>

template<typename K, typename T>
struct umap_iterator
{
    using MapType = std::unordered_map<K, T>;

    umap_iterator(const MapType::const_iterator& inElementIterator, const MapType::const_iterator& inMapEnd):
        iterator{inElementIterator}, map_end{inMapEnd} {}

    constexpr operator bool() const
    { return iterator != map_end; }

    constexpr MapType::pointer operator->() const
    { return iterator.operator->(); }

    const MapType::const_iterator iterator{};
    const MapType::const_iterator map_end{};
};

template<typename K, typename T>
struct map_iterator
{
    using MapType = std::map<K, T>;

    map_iterator(const MapType::const_iterator& inElementIterator, const MapType::const_iterator& inMapEnd):
        iterator{inElementIterator}, map_end{inMapEnd} {}

    constexpr operator bool() const
    { return iterator != map_end; }

    constexpr MapType::pointer operator->() const
    { return iterator.operator->(); }

    const MapType::const_iterator iterator{};
    const MapType::const_iterator map_end{};
};

template<typename K, typename T>
    umap_iterator<K, T> find_in_umap(const std::unordered_map<K, T>& inMap, const K& inKey)
    { return umap_iterator<K, T>{inMap.find(inKey), inMap.end()}; }

template<typename K, typename T>
    map_iterator<K, T> find_in_map(const std::unordered_map<K, T>& inMap, const K& inKey)
    { return map_iterator<K, T>{inMap.find(inKey), inMap.end()}; }

#endif // CCARGO_MAP_FIND_H*/

#ifndef CCARGO_TYPEDEFS_AND_STUFF_H
#define CCARGO_TYPEDEFS_AND_STUFF_H

#include <string>
#include <unordered_set>

namespace CCargo
{
    using StringList_t = std::unordered_set<std::string>;
    using StringListArg_t = std::initializer_list<std::string>;

    template<typename T>
        concept String_t = std::same_as<T, std::string> or std::convertible_to<T, std::string>;
}

#endif // CCARGO_TYPEDEFS_AND_STUFF_H

#ifndef CCARGO_BAD_RESERVED_KEYWORD_WORKAROUND_H
#define CCARGO_BAD_RESERVED_KEYWORD_WORKAROUND_H

// I fucking hate that 'register' is deprecated and unused but still fucking reserved
// Let me name functions 'register', god damnit!!
#define register registerr

#endif // CCARGO_BAD_RESERVED_KEYWORD_WORKAROUND_H

#ifndef FARG_H
#define FARG_H

#include <string>

#define FARG(T) const T&
#define FAUTO FARG(auto)

template<typename T>
    using Farg = FARG(T);

using Sarg = Farg<std::string>;

#endif // FARG_H

#ifndef MUTEX_H
#define MUTEX_H

#include <mutex>

using Mutex  = std::mutex;
using RMutex = std::recursive_mutex;
template<typename T>
    using LockGuard  = const std::lock_guard<T>;
template<typename T>
    using ScopedLock = std::scoped_lock<T>;

#define LOCK_MUTEX(mutex) LockGuard<Mutex> _lock{mutex}
#define LOCK_RMUTEX(mutex) LockGuard<RMutex> _lock{mutex}

#endif // MUTEX_H

#ifndef NOSTALGIA_TYPEDEFS_H
#define NOSTALGIA_TYPEDEFS_H

// Redefining common type shorthands (bc Windows is old and he... he forgets things sometimes, okay, kid?)
using uint32 = unsigned int;
using uint64 = unsigned long;
using uint   = uint32;
using ushort = unsigned short;
using uchar  = unsigned char;

// Stolen from [Godot](core/typedefs.h#L348) and edited to include Clang
#if defined(__clang__)
#   define likely(x) __builtin_expect(!!(x), 1)
#   define unlikely(x) __builtin_expect(!!(x), 0)
#   define how_likely(x, prob) __builtin_expect_with_probability(!!(x), 1, prob) // how hungry...?
#   define how_unlikely(x, prob) __builtin_expect_with_probability(!!(x), 0, prob)
#elif defined(__GNUC__)
#   define likely(x) __builtin_expect(!!(x), 1)
#   define unlikely(x) __builtin_expect(!!(x), 0)
#   define how_likely(x, prob) __builtin_expect(!!(x), 1)
#   define how_unlikely(x, prob) __builtin_expect(!!(x), 0)
#else
#   define likely(x) x
#   define unlikely(x) x
#   define how_likely(x, prob) x
#   define how_unlikely(x, prob) x
#endif

#endif // NOSTALGIA_TYPEDEFS_H
