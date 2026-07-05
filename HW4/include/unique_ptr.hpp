#ifndef UNIQUE_PTR_HPP
#define UNIQUE_PTR_HPP

// Implementation of the UniquePtr template declared in unique_ptr.h.

template <typename T>
UniquePtr<T>::UniquePtr() : _p{nullptr} {}

template <typename T>
UniquePtr<T>::UniquePtr(T* p) : _p{p} {}

template <typename T>
UniquePtr<T>::UniquePtr(UniquePtr&& other) noexcept : _p{other._p} {
    other._p = nullptr;
}

template <typename T>
UniquePtr<T>& UniquePtr<T>::operator=(UniquePtr&& other) noexcept {
    if (this != &other) {
        delete _p;
        _p = other._p;
        other._p = nullptr;
    }
    return *this;
}

template <typename T>
UniquePtr<T>::~UniquePtr() {
    delete _p;
    _p = nullptr;
}

template <typename T>
T* UniquePtr<T>::get() const {
    return _p;
}

template <typename T>
T& UniquePtr<T>::operator*() const {
    return *_p;
}

template <typename T>
T* UniquePtr<T>::operator->() const {
    return _p;
}

template <typename T>
void UniquePtr<T>::reset() {
    delete _p;
    _p = nullptr;
}

template <typename T>
void UniquePtr<T>::reset(T* p) {
    if (_p != p) {
        delete _p;
        _p = p;
    }
}

template <typename T>
T* UniquePtr<T>::release() {
    T* tmp{_p};
    _p = nullptr;  // relinquish ownership; caller must delete
    return tmp;
}

template <typename T>
UniquePtr<T>::operator bool() const {
    return _p != nullptr;
}

template <typename T, typename... Args>
UniquePtr<T> make_unique(Args&&... args) {
    return UniquePtr<T>(new T(std::forward<Args>(args)...));
}

#endif  // UNIQUE_PTR_HPP
