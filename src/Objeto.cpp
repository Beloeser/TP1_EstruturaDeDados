#include "../include/Objeto.hpp"

Objeto::Objeto() : id(0), x(0), y(0), largura(0) {}

Objeto::Objeto(int id, double x, double y, double largura) 
    : id(id), x(x), y(y), largura(largura) {}

int Objeto::getId() const {
    return id;
}

double Objeto::getX() const {
    return x;
}

double Objeto::getY() const {
    return y;
}

double Objeto::getLargura() const {
    return largura;
}

void Objeto::setX(double x) {
    this->x = x;
}

void Objeto::setY(double y) {
    this->y = y;
}

double Objeto::getInicio() const {
    return x - largura / 2.0;
}

double Objeto::getFim() const {
    return x + largura / 2.0;
}