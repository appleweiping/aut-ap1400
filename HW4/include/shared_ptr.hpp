#ifndef SHARED_PTR_HPP
#define SHARED_PTR_HPP

// Implementation of the SharedPtr template declared in shared_ptr.h.

template <typename T>
SharedPtr<T>::SharedPtr() : _p{nullptr}, _count{nullptr} {}

template <typename T>
SharedPtr<T>::SharedPtr(T* p)
    : _p{p}, _count{p ? new size_t{1} : nullptr} {}

template <typename T>
SharedPtr<T>::SharedPtr(const SharedPtr& other)
    : _p{other._p}, _count{other._count} {
    if (_count != nullptr)
        ++(*_count);
}

template <typename T>
void SharedPtr<T>::release() {
    if (_count != nullptr) {
        --(*_count);
        if (*_count == 0) {
            delete _p;
            delete _count;
        }
    }
    _p = nullptr;
    _count = nullptr;
}

template <typename T>
SharedPtr<T>& SharedPtr<T>::operator=(const SharedPtr& other) {
    if (this == &other || _p == other._p)
        return *this;  // guard against self-assignment
    release();
    _p = other._p;
    _count = other._count;
    if (_count != nullptr)
        ++(*_count);
    return *this;
}

template <typename T>
SharedPtr<T>::~SharedPtr() {
    release();
}

template <typename T>
size_t SharedPtr<T>::use_count() const {
    return _count != nullptr ? *_count : 0;
}

template <typename T>
T* SharedPtr<T>::get() const {
    return _p;
}

template <typename T>
T& SharedPtr<T>::operator*() const {
    return *_p;
}

template <typename T>
T* SharedPtr<T>::operator->() const {
    return _p;
}

template <typename T>
void SharedPtr<T>::reset() {
    release();
}

template <typename T>
void SharedPtr<T>::reset(T* p) {
    release();
    _p = p;
    _count = p ? new size_t{1} : nullptr;
}

template <typename T>
SharedPtr<T>::operator bool() const {
    return _p != nullptr;
}

template <typename T, typename... Args>
SharedPtr<T> make_shared(Args&&... args) {
    return SharedPtr<T>(new T(std::forward<Args>(args)...));
}

#endif  // SHARED_PTR_HPP
