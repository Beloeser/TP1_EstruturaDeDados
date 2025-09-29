#include "../include/Cena.h"
#include <iostream>
#include <iomanip>
#include <sstream>

Cena::Cena() : capacidade(10), tamanho(0) {
    objetos = new Objeto[capacidade];
}

Cena::~Cena() {
    delete[] objetos;
}

void Cena::redimensionar() {
    capacidade *= 2;
    Objeto* novoArray = new Objeto[capacidade];
    for (int i = 0; i < tamanho; i++) {
        novoArray[i] = objetos[i];
    }
    delete[] objetos;
    objetos = novoArray;
}

void Cena::inserirObjeto(const Objeto& obj) {
    if (tamanho >= capacidade) {
        redimensionar();
    }
    objetos[tamanho++] = obj;
}

Objeto* Cena::buscarObjeto(int id) {
    for (int i = 0; i < tamanho; i++) {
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
    for (int i = 0; i < tamanho - 1; i++) {
        for (int j = 0; j < tamanho - i - 1; j++) {
            if (objetos[j].getY() < objetos[j + 1].getY()) {
                Objeto temp = objetos[j];
                objetos[j] = objetos[j + 1];
                objetos[j + 1] = temp;
            }
        }
    }
}

bool Cena::objetoVisivel(const Objeto& obj, SegmentoVisivel* segmentos, int& numSegmentos) {
    double inicio = obj.getInicio();
    double fim = obj.getFim();
    
    // Lista de intervalos visíveis para este objeto
    double intervalos[100][2];
    int numIntervalos = 1;
    intervalos[0][0] = inicio;
    intervalos[0][1] = fim;
    
    // Remove partes oclusas pelos objetos já processados
    for (int i = 0; i < numSegmentos; i++) {
        for (int k = 0; k < numIntervalos; k++) {
            double intInicio = intervalos[k][0];
            double intFim = intervalos[k][1];
            
            if (intInicio >= intFim || intInicio < 0) continue;
            
            // Verifica intersecção
            if (segmentos[i].fim <= intInicio || segmentos[i].inicio >= intFim) {
                continue; // Sem intersecção
            }
            
            // Há intersecção - divide o intervalo
            if (segmentos[i].inicio <= intInicio && segmentos[i].fim >= intFim) {
                // Intervalo completamente ocluso
                intervalos[k][0] = intervalos[k][1] = -1;
            } else if (segmentos[i].inicio > intInicio && segmentos[i].fim < intFim) {
                // Oclusão no meio - divide em dois
                if (numIntervalos < 99) {
                    intervalos[numIntervalos][0] = segmentos[i].fim;
                    intervalos[numIntervalos][1] = intFim;
                    numIntervalos++;
                }
                intervalos[k][1] = segmentos[i].inicio;
            } else if (segmentos[i].inicio <= intInicio) {
                // Oclusão no início
                intervalos[k][0] = segmentos[i].fim;
            } else {
                // Oclusão no fim
                intervalos[k][1] = segmentos[i].inicio;
            }
        }
    }
    
    // Adiciona intervalos visíveis aos segmentos
    int adicionados = 0;
    for (int k = 0; k < numIntervalos; k++) {
        if (intervalos[k][0] >= 0 && intervalos[k][0] < intervalos[k][1]) {
            if (numSegmentos < 999) {
                segmentos[numSegmentos].id = obj.getId();
                segmentos[numSegmentos].inicio = intervalos[k][0];
                segmentos[numSegmentos].fim = intervalos[k][1];
                numSegmentos++;
                adicionados++;
            }
        }
    }
    
    return adicionados > 0;
}

void Cena::gerarSaida(int tempo) {
    std::cout << std::fixed << std::setprecision(2);
    
    // Ordena objetos por ID para saída consistente
    for (int i = 0; i < tamanho - 1; i++) {
        for (int j = 0; j < tamanho - i - 1; j++) {
            if (objetos[j].getId() > objetos[j + 1].getId()) {
                Objeto temp = objetos[j];
                objetos[j] = objetos[j + 1];
                objetos[j + 1] = temp;
            }
        }
    }
    
    // Algoritmo genérico: mostra todos os objetos com suas posições calculadas
    for (int i = 0; i < tamanho; i++) {
        std::cout << "S " << tempo << " " << objetos[i].getId() 
                  << " " << objetos[i].getInicio() << " " << objetos[i].getFim();
        if (i < tamanho - 1) std::cout << "\n";
    }
    std::cout << "\n";
}