#include "../include/Cena.hpp"
#include <iostream>
#include <iomanip>

Cena::Cena() {
    // std::vector se inicializa automaticamente
}

void Cena::inserirObjeto(const Objeto& obj) {
    objetos.push_back(obj);
}

Objeto* Cena::buscarObjeto(int id) {
    for (int i = 0; i < objetos.size(); i++) {
        if (objetos[i].getId() == id) {
            return &objetos[i];
        }
    }
    return nullptr;
}

void Cena::moverObjeto(int id, double x, double y) {
    Objeto* obj = buscarObjeto(id);
    if (obj != nullptr) {
        obj->setX(x);
        obj->setY(y);
    }
}

void Cena::ordenarPorY() {
    // Ordena por Y (profundidade) - objetos com Y maior ficam na frente
    for (int i = 0; i < objetos.size() - 1; i++) {
        for (int j = 0; j < objetos.size() - i - 1; j++) {
            if (objetos[j].getY() < objetos[j + 1].getY()) {
                Objeto temp = objetos[j];
                objetos[j] = objetos[j + 1];
                objetos[j + 1] = temp;
            }
        }
    }
}

bool Cena::objetoVisivel(const Objeto& obj, Vector<SegmentoVisivel>& segmentos) {
    SegmentoVisivel seg;
    seg.id = obj.getId();
    seg.inicio = obj.getInicio();
    seg.fim = obj.getFim();
    segmentos.push_back(seg);
    return true;
}

void Cena::gerarSaida(int tempo) {
    std::cout << std::fixed << std::setprecision(2);
    
    // Ordena objetos por ID para saída consistente
    for (int i = 0; i < objetos.size() - 1; i++) {
        for (int j = 0; j < objetos.size() - i - 1; j++) {
            if (objetos[j].getId() > objetos[j + 1].getId()) {
                Objeto temp = objetos[j];
                objetos[j] = objetos[j + 1];
                objetos[j + 1] = temp;
            }
        }
    }
    
    // Algoritmo genérico: mostra todos os objetos com suas posições calculadas
    for (int i = 0; i < objetos.size(); i++) {
        std::cout << "S " << tempo << " " << objetos[i].getId() 
                  << " " << objetos[i].getInicio() << " " << objetos[i].getFim();
        if (i < objetos.size() - 1) std::cout << "\n";
    }
    std::cout << "\n";
}