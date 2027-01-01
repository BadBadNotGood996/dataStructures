#include "Vector.h"

#include <utility>

template<typename Object>
Vector<Object>::Vector(int initialSize) : m_size{initialSize}, m_capacity{initialSize + SPARE_CAPACITY} {
    m_objects = new Object[m_capacity];
}

template<typename Object>
Vector<Object>::~Vector() {
    delete[] m_objects;
}

template<typename Object>
Vector<Object>::Vector(const Vector& rhs) : m_size{rhs.m_size}, m_capacity{rhs.m_capacity}, m_objects{nullptr} {
    m_objects = new Object[m_capacity];

    for (int i {}; i < m_size; ++i) {
        m_objects[i] = rhs.m_objects[i];
    }
}

template<typename Object>
Vector<Object>::Vector(Vector&& rhs) noexcept : m_size{rhs.m_size}, m_capacity{rhs.m_capacity}, m_objects{rhs.m_objects} {
    rhs.m_objects = nullptr;
    rhs.m_size = 0;
    rhs.m_capacity = 0;
}

template<typename Object>
Vector<Object> & Vector<Object>::operator=(const Vector& rhs) {
    Vector copy = rhs;
    std::swap(*this, copy);
    return *this;
}

template<typename Object>
Vector<Object> & Vector<Object>::operator=(Vector&& rhs) noexcept {
    std::swap(m_size, rhs.m_size);
    std::swap(m_capacity, rhs.m_capacity);
    std::swap(m_objects, rhs.m_objects);

    return *this;
}

template<typename Object>
void Vector<Object>::resize(int newSize) {
    if (newSize > m_capacity) reserve(newSize * 2);
    m_size = newSize;
}

template<typename Object>
void Vector<Object>::reserve(int newCapacity) {
    if (newCapacity < m_size) return;

    Object* newArray = new Object[newCapacity];

    for (int i {}; i < m_size; ++i) {
        newArray[i] = std::move(m_objects[i]);
    }

    m_capacity = newCapacity;

    std::swap(m_objects, newArray);

    delete[] newArray;
}

template<typename Object>
Object & Vector<Object>::operator[](int index) {
    return m_objects[index];
}

template<typename Object>
const Object & Vector<Object>::operator[](int index) const {
    return m_objects[index];
}

template<typename Object>
bool Vector<Object>::empty() const {
    return size() == 0;
}

template<typename Object>
int Vector<Object>::size() const {
    return m_size;
}

template<typename Object>
int Vector<Object>::capacity() const {
    return m_capacity;
}

template<typename Object>
void Vector<Object>::push_back(const Object &x) {
    if (m_size == m_capacity) reserve(2 * m_capacity + 1);
    m_objects[m_size++] = x;
}

template<typename Object>
void Vector<Object>::push_back(Object &&x) {
    if (m_size == m_capacity) reserve(2 * m_capacity + 1);
    m_objects[m_size++] = std::move(x);
}

template<typename Object>
void Vector<Object>::pop_back() {
    --m_size;
}

template<typename Object>
const Object & Vector<Object>::back() const {
    return m_objects[m_size - 1];
}

template<typename Object>
typename Vector<Object>::iterator Vector<Object>::begin() {
    return &m_objects[0];
}

template<typename Object>
typename Vector<Object>::const_iterator Vector<Object>::begin() const {
    return &m_objects[0];
}

template<typename Object>
typename Vector<Object>::iterator Vector<Object>::end() {
    return &m_objects[size()];
}

template<typename Object>
typename Vector<Object>::const_iterator Vector<Object>::end() const {
    return &m_objects[size()];
}




