#ifndef SHARED_PTR
#define SHARED_PTR

#include <cstddef>
#include <utility>

template <typename T>
class SharedPtr {
public:
    SharedPtr();
    explicit SharedPtr(T* p);

    // Copies share ownership and bump the reference count.
    SharedPtr(const SharedPtr& other);
    SharedPtr& operator=(const SharedPtr& other);

    ~SharedPtr();

    size_t use_count() const;

    T* get() const;
    T& operator*() const;
    T* operator->() const;

    void reset();
    void reset(T* p);

    explicit operator bool() const;

private:
    T* _p;
    size_t* _count;  // shared reference counter (nullptr when empty)

    void release();  // drop one reference, freeing when it hits zero
};

template <typename T, typename... Args>
SharedPtr<T> make_shared(Args&&... args);

#include "shared_ptr.hpp"

#endif  // SHARED_PTR
