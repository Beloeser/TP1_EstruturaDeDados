#ifndef CENA_HPP
#define CENA_HPP

#include "Objeto.hpp"
#include "Vector.hpp"

struct SegmentoVisivel {
    int id;
    double inicio;
    double fim;
};

class Cena {
private:
    Vector<Objeto> objetos;
    
    void ordenarPorY();
    bool objetoVisivel(const Objeto& obj, Vector<SegmentoVisivel>& segmentos);

public:
    Cena();
    
    void inserirObjeto(const Objeto& obj);
    void moverObjeto(int id, double x, double y);
    void gerarSaida(int tempo);
    
    Objeto* buscarObjeto(int id);
};

#endif