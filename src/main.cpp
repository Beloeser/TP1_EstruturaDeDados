#include "../include/Cena.hpp"
#include <iostream>
#include <string>

int main() {
    Cena cena;
    std::string comando;
    
    while (std::cin >> comando) {
        if (comando == "O") {
            int id;
            double x, y, largura;
            std::cin >> id >> x >> y >> largura;
            
            Objeto obj(id, x, y, largura);
            cena.inserirObjeto(obj);
            
        } else if (comando == "M") {
            int tempo, id;
            double x, y;
            std::cin >> tempo >> id >> x >> y;
            
            cena.moverObjeto(id, x, y);
            
        } else if (comando == "C") {
            int tempo;
            std::cin >> tempo;
            cena.gerarSaida(tempo);
        }
    }
    
    return 0;
}