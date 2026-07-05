#ifndef UNIQUE_PTR
#define UNIQUE_PTR

#include <cstddef>
#include <utility>

template <typename T>
class UniquePtr {
public:
    UniquePtr();
    explicit UniquePtr(T* p);

    // UniquePtr owns its resource exclusively: copying is forbidden.
    UniquePtr(const UniquePtr& other) = delete;
    UniquePtr& operator=(const UniquePtr& other) = delete;

    // Moving transfers ownership (used by make_unique's brace-init).
    UniquePtr(UniquePtr&& other) noexcept;
    UniquePtr& operator=(UniquePtr&& other) noexcept;

    ~UniquePtr();

    T* get() const;
    T& operator*() const;
    T* operator->() const;

    void reset();
    void reset(T* p);
    T* release();

    // Usable in a boolean context (if (ptr) ...).
    explicit operator bool() const;

private:
    T* _p;
};

template <typename T, typename... Args>
UniquePtr<T> make_unique(Args&&... args);

#include "unique_ptr.hpp"

#endif  // UNIQUE_PTR
