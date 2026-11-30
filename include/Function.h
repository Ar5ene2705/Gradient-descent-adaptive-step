#ifndef FUNCTION_H
#define FUNCTION_H

#include "Point.h"
#include <iostream>
#include <ostream>

class Function
{
  public:
    class CritPointNotFoundException {}; // classe di supporto in caso GradientDescent non trovi un punto critico
    // costruttore
    Function(double minValue = 0); // costruttore della funzione

    double CurrentError(double fInPk); // calcolo errore nel punto corrente
    Point GradientDescent(Point p0, int maxIterations = 100000, double tolerance = 0.00001, double step = 0.25); // algoritmo di discesa del gradiente per trovare il minimo
    
    
    // funzioni che vanno = 0 cosi' da non poter essere
    // invocare dalla classe padre
    virtual double f(Point p) const = 0; // calcolo della funzione nel punto, nel caso sia chiamata direttamente dall'utente da come risultato 0
    virtual double GradientX(Point p) const = 0; // componente x del gradiente nel punto
    virtual double GradientY(Point p) const = 0; // componente y del gradiente nel punto
    virtual ~Function() = default; // conviene dichiarare il distruttore virtuale in caso venisse creato un Function* f = new func_n
    // funzioni comuni a tutte e 8 le funzioni
    

  private:
    int k = 0;
    Point pk;
    double minValue;
    double GradientNorm(double dxInPk, double dyInPk);                    // norma del gradiente per calcolo GradientDescent
    Point NextStep(Point pk, double dxInPk, double dyInPk, double baseStep);   // passo successivo per GradientDescent (ovvero il prossimo punto da controllare)
    double MinValue() {return minValue;}                                                   // getter minValue
    std::ostream &toString();                                                               // toString come da specifiche
};

double Pi();

#endif
