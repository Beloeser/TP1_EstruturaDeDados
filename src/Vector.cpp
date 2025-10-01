#include "../include/Vector.hpp"
#include "../include/Objeto.hpp"
#include "../include/Cena.hpp"

template<typename T>
Vector<T>::Vector() : data(nullptr), capacidade(10), tamanho(0) {
    data = new T[capacidade];
}

template<typename T>
Vector<T>::~Vector() {
    delete[] data;
}

template<typename T>
Vector<T>::Vector(const Vector& other) : capacidade(other.capacidade), tamanho(other.tamanho) {
    data = new T[capacidade];
    for (int i = 0; i < tamanho; i++) {
        data[i] = other.data[i];
    }
}

template<typename T>
Vector<T>& Vector<T>::operator=(const Vector& other) {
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

template<typename T>
void Vector<T>::redimensionar() {
    capacidade *= 2;
    T* novoData = new T[capacidade];
    for (int i = 0; i < tamanho; i++) {
        novoData[i] = data[i];
    }
    delete[] data;
    data = novoData;
}

template<typename T>
void Vector<T>::push_back(const T& item) {
    if (tamanho >= capacidade) {
        redimensionar();
    }
    data[tamanho++] = item;
}

template<typename T>
T& Vector<T>::operator[](int index) {
    return data[index];
}

template<typename T>
const T& Vector<T>::operator[](int index) const {
    return data[index];
}

template<typename T>
int Vector<T>::size() const {
    return tamanho;
}

template<typename T>
bool Vector<T>::empty() const {
    return tamanho == 0;
}

template<typename T>
void Vector<T>::clear() {
    tamanho = 0;
}

template<typename T>
T* Vector<T>::begin() {
    return data;
}

template<typename T>
T* Vector<T>::end() {
    return data + tamanho;
}

template<typename T>
const T* Vector<T>::begin() const {
    return data;
}

template<typename T>
const T* Vector<T>::end() const {
    return data + tamanho;
}

template class Vector<Objeto>;
template class Vector<SegmentoVisivel>;