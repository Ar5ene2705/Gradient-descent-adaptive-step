#include <cmath>
#include "../include/Function.h"

Function::Function(double minValue)     //costruttore
  : minValue{minValue}
{}

double Function::CurrentError(double f_in_pk)
            {
            return f_in_pk - MinValue();
            }

Point Function::GradientDescent(Point p0, int maxIterations, double tolerance, double step)
{
  k = 0;
  while (k < maxIterations)
  {
    pk = p0;
    if (GradientNorm(GradientX(p0), GradientY(p0)) < tolerance)       // si ferma se è nella tolleranza
    {
      std::cout << "Trovato un possibile punto critico: ";
      toString();                                                   // e chiama toString
      return p0;
    }
    else
    {
      p0 = NextStep(p0, GradientX(p0), GradientY(p0), step);
      if (k % 10 == 0)
      {
        toString(); // toString viene chiamato comunque ogni 10 iterazioni
      }
      ++k;
    }
  }
  pk = p0;
  toString();
  throw CritPointNotFound();
}

double Function::GradientNorm(double dxInPk, double dyInPk)
{
  return sqrt(std::pow(dxInPk, 2) + std::pow(dyInPk, 2));
}

Point Function::NextStep(Point pk, double dxInPk, double dyInPkk, double step)
{
  double new_x = pk.GetX() - (step * dxInPk);
  double new_y = pk.GetY() - (step * dyInPkk);
  Point next_p{new_x, new_y};
  return next_p;
}

std::ostream &Function::toString()
{
  return std::cout << "Numero iterazioni: " << k << '\t'
                   << "Passo corrente: " << pk << '\t'
                   << "Funzione nel passo corrente: " << f(pk) << '\t'
                   << "Errore corrente: "
                   << CurrentError(f(pk)) << '\t'
                   << "Norma del gradiente nel passo corrente: "
                   << GradientNorm(GradientX(pk), GradientY(pk)) << '\n';
}

double Pi()
{
  return atan(1) * 4;
}