#include <cmath>
#include "../include/Function.h"

Function::Function(double minValue)     //costruttore
  : minValue{minValue}
{}

double Function::CurrentError(double fInCurrPoint)
            {
            return fInCurrPoint - MinValue();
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
  throw CritPointNotFoundException();
}

double Function::GradientNorm(double dxInCurrPoint, double dyInCurrPoint)
{
  return sqrt(std::pow(dxInCurrPoint, 2) + std::pow(dyInCurrPoint, 2));
}

Point Function::NextStep(Point currPoint, double dxInCurrPoint, double dyInCurrPoint, double baseStep)
{
  double step = baseStep;
  double beta = 0.5;
  double armijoConstant = 1e-4;
  double stepTolerance = 1e-12;
  double new_x = currPoint.GetX() - (step * dxInCurrPoint);
  double new_y = currPoint.GetY() - (step * dyInCurrPoint);
  double fInCurrPoint = f(currPoint);
  double gradientNormSquared = std::pow(GradientNorm(dxInCurrPoint, dyInCurrPoint), 2);
  Point next_p{new_x, new_y};
  while (f(next_p) > fInCurrPoint - (armijoConstant * step * gradientNormSquared) && step > stepTolerance)
  {
    step *= beta;
    new_x = currPoint.GetX() - (step * dxInCurrPoint);
    new_y = currPoint.GetY() - (step * dyInCurrPoint);
    next_p = Point{new_x, new_y};
  }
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