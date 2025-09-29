#ifndef CENA_H
#define CENA_H

#include "Objeto.h"

struct SegmentoVisivel {
    int id;
    double inicio;
    double fim;
};

class Cena {
private:
    Objeto* objetos;
    int capacidade;
    int tamanho;
    
    void redimensionar();
    void ordenarPorY();
    bool objetoVisivel(const Objeto& obj, SegmentoVisivel* segmentos, int& numSegmentos);

public:
    Cena();
    ~Cena();
    
    void inserirObjeto(const Objeto& obj);
    void moverObjeto(int id, double x, double y);
    void gerarSaida(int tempo);
    
    Objeto* buscarObjeto(int id);
};

#endif