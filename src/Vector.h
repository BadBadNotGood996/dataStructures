#ifndef DATASTRUCTURES_VECTOR_H
#define DATASTRUCTURES_VECTOR_H

template<typename Object>
class Vector {
public:
    explicit Vector(int initialSize = 0);
    ~Vector();
    Vector(const Vector& rhs); // copy ctor
    Vector(Vector&& rhs) noexcept ; // move ctor;
    Vector& operator=(const Vector& rhs); // copy assignment
    Vector& operator=(Vector&& rhs) noexcept ; // move assignment

    void resize(int newSize);
    void reserve(int newCapacity);

    Object& operator[](int index);
    const Object& operator[](int index) const;

    bool empty() const;
    int size() const;
    int capacity() const;

    void push_back(const Object& x);
    void push_back(Object&& x);

    void pop_back();

    const Object& back() const;

    typedef Object* iterator;
    typedef const Object* const_iterator;

    iterator begin();
    const_iterator begin() const;
    iterator end();
    const_iterator end() const;

    static const int SPARE_CAPACITY = 16;

private:
    int m_size;
    int m_capacity;
    Object* m_objects;
};


#endif //DATASTRUCTURES_VECTOR_H
