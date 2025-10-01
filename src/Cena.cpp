#include "../include/Cena.hpp"
#include <iostream>
#include <algorithm>

Cena::Cena() {}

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
    double inicio = obj.getInicio();
    double fim = obj.getFim();
    
    Vector<SegmentoVisivel> novosSegmentos;
    
    for (int i = 0; i < segmentos.size(); i++) {
        if (fim <= segmentos[i].inicio || inicio >= segmentos[i].fim) {
            novosSegmentos.push_back(segmentos[i]);
        } else {
            if (segmentos[i].inicio < inicio) {
                SegmentoVisivel seg;
                seg.id = segmentos[i].id;
                seg.inicio = segmentos[i].inicio;
                seg.fim = inicio;
                novosSegmentos.push_back(seg);
            }
            if (segmentos[i].fim > fim) {
                SegmentoVisivel seg;
                seg.id = segmentos[i].id;
                seg.inicio = fim;
                seg.fim = segmentos[i].fim;
                novosSegmentos.push_back(seg);
            }
        }
    }
    
    SegmentoVisivel novoSeg;
    novoSeg.id = obj.getId();
    novoSeg.inicio = inicio;
    novoSeg.fim = fim;
    novosSegmentos.push_back(novoSeg);
    
    segmentos = novosSegmentos;
    return true;
}

void Cena::gerarSaida(int tempo) {
    ordenarPorY();
    
    Vector<SegmentoVisivel> segmentosVisiveis;
    
    for (int i = 0; i < objetos.size(); i++) {
        objetoVisivel(objetos[i], segmentosVisiveis);
    }
    
    for (int i = 0; i < segmentosVisiveis.size() - 1; i++) {
        for (int j = 0; j < segmentosVisiveis.size() - i - 1; j++) {
            if (segmentosVisiveis[j].id > segmentosVisiveis[j + 1].id) {
                SegmentoVisivel temp = segmentosVisiveis[j];
                segmentosVisiveis[j] = segmentosVisiveis[j + 1];
                segmentosVisiveis[j + 1] = temp;
            }
        }
    }
    
    std::cout.precision(2);
    std::cout << std::fixed;
    for (int i = 0; i < segmentosVisiveis.size(); i++) {
        std::cout << "S " << tempo << " " << segmentosVisiveis[i].id
                  << " " << segmentosVisiveis[i].inicio 
                  << " " << segmentosVisiveis[i].fim << "\n";
    }
}