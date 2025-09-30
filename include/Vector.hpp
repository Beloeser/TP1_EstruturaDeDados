#ifndef VECTOR_HPP
#define VECTOR_HPP

template<typename T>
class Vector {
private:
    T* data;
    int capacidade;
    int tamanho;
    
    void redimensionar() {
        capacidade *= 2;
        T* novoData = new T[capacidade];
        for (int i = 0; i < tamanho; i++) {
            novoData[i] = data[i];
        }
        delete[] data;
        data = novoData;
    }

public:
    Vector() : data(nullptr), capacidade(10), tamanho(0) {
        data = new T[capacidade];
    }
    
    ~Vector() {
        delete[] data;
    }
    
    Vector(const Vector& other) : capacidade(other.capacidade), tamanho(other.tamanho) {
        data = new T[capacidade];
        for (int i = 0; i < tamanho; i++) {
            data[i] = other.data[i];
        }
    }
    
    Vector& operator=(const Vector& other) {
        if (this != &other) {
            delete[] data;
            capacidade = other.capacidade;
            tamanho = other.tamanho;
            data = new T[capacidade];
            for (int i = 0; i < tamanho; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }
    
    void push_back(const T& item) {
        if (tamanho >= capacidade) {
            redimensionar();
        }
        data[tamanho++] = item;
    }
    
    T& operator[](int index) {
        return data[index];
    }
    
    const T& operator[](int index) const {
        return data[index];
    }
    
    int size() const {
        return tamanho;
    }
    
    bool empty() const {
        return tamanho == 0;
    }
    
    void clear() {
        tamanho = 0;
    }
    
    // Iteradores simples
    T* begin() { return data; }
    T* end() { return data + tamanho; }
    const T* begin() const { return data; }
    const T* end() const { return data + tamanho; }
};

#endif