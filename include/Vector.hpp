#ifndef VECTOR_HPP
#define VECTOR_HPP

template<typename T>
class Vector {
private:
    T* data;
    int capacidade;
    int tamanho;
    
    void redimensionar();

public:
    Vector();
    ~Vector();
    Vector(const Vector& other);
    Vector& operator=(const Vector& other);
    
    void push_back(const T& item);
    T& operator[](int index);
    const T& operator[](int index) const;
    
    int size() const;
    bool empty() const;
    void clear();
    
    T* begin();
    T* end();
    const T* begin() const;
    const T* end() const;
};

#endif