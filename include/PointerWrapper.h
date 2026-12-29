#ifndef POINTERWRAPPER_H
#define POINTERWRAPPER_H

#include <utility>
#include <iostream>

/**
 * Move-only owning wrapper for a dynamically allocated object.
 * Copy operations are disabled; destruction releases the managed object.
 */
template<typename T>
class PointerWrapper {
private:
    T* ptr;  // Raw pointer to the managed object

public:
    // ========== CONSTRUCTION AND DESTRUCTION ==========

    /**
     * Default constructor - creates empty wrapper
     */
    PointerWrapper() : ptr(nullptr) {}

    /**
     * Constructor from raw pointer - wraps the pointer
     */
    explicit PointerWrapper(T* p) : ptr(p) {}

    /** Delete the managed object. */
    ~PointerWrapper(){
        delete ptr;
    }

    // ========== COPY OPERATIONS (DELETED) ==========

    /**
     * Copy constructor is DELETED
     */
    PointerWrapper(const PointerWrapper& other) = delete;

    /**
     * Copy assignment is DELETED
     */
    PointerWrapper& operator=(const PointerWrapper& other) = delete;

    // ========== MOVE OPERATIONS ==========

    /** Transfer the pointer and empty the source wrapper. */
    PointerWrapper(PointerWrapper&& other) noexcept : ptr(other.ptr) {
        other.ptr = nullptr;
    }

    /** Delete the current object and transfer the source pointer. */
    PointerWrapper& operator=(PointerWrapper&& other) noexcept {
        delete ptr;
        ptr = other.ptr;
        other.ptr = nullptr;
        return *this;
    }

    // ========== ACCESS OPERATIONS ==========

    /** Return a reference to the managed object; throw if empty. */

    T& operator*() const {
        if (!ptr)
            throw std::runtime_error("cannot dereference null ptr");
        return *ptr;
    };

    /** Return the managed pointer; throw if empty. */
    T* operator->() const {
        if (!ptr)
            throw std::runtime_error("cannot access null ptr");
        return ptr;
    }

    /** Return the managed pointer without transferring ownership; throw if empty. */
    T* get() const {
        if (!ptr)
            throw std::runtime_error("cannot access null ptr");
        return ptr;
    }

    // ========== OWNERSHIP MANAGEMENT ==========

    /** Return the pointer and relinquish ownership without deleting it. */
    T* release() {
        T* temp = ptr;
        ptr = nullptr;
        return temp;
    }

    /** Replace the managed pointer, deleting the old object if different. */
    void reset(T* new_ptr = nullptr) {
        if (new_ptr != ptr){
            delete ptr;
            ptr = new_ptr;
        }
    }

    // ========== UTILITY FUNCTIONS ==========

    /** Test whether the wrapper owns an object. */
    explicit operator bool() const {
        return ptr;
    }

    /**
     * Swap two PointerWrapper objects
     */
    void swap(PointerWrapper& other) noexcept {
        std::swap(ptr, other.ptr);
    }
};

// ========== NON-MEMBER FUNCTIONS ==========

/**
 * Helper function to create PointerWrapper
 */
template<typename T, typename... Args>
PointerWrapper<T> make_pointer_wrapper(Args&&... args) {
    return PointerWrapper<T>(new T(std::forward<Args>(args)...));
}

/** Swap ownership by delegating to the member swap. */
template<typename T>
void swap(PointerWrapper<T>& lhs, PointerWrapper<T>& rhs) noexcept {
    lhs.swap(rhs);
}

#endif // POINTERWRAPPER_H