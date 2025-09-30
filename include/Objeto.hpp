#ifndef OBJETO_H
#define OBJETO_H

class Objeto {
private:
    int id;
    double x, y;
    double largura;

public:
    Objeto();
    Objeto(int id, double x, double y, double largura);
    
    int getId() const;
    double getX() const;
    double getY() const;
    double getLargura() const;
    
    void setX(double x);
    void setY(double y);
    
    double getInicio() const;
    double getFim() const;
};

#endif