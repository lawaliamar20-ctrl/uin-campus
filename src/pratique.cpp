#include <iostream>
using namespace std;
// définition de la fonction somme qui calcul la somme de deux réels
double somme(double a, double b)
{
    double r;
    r = a + b;
    return r;
}
// définition de la fonction somme qui calcul la somme de deux entiers
double somme(int a, int b)
{
    double r;
    r = a + b;
    return r;
}
// définition de la fonction somme qui calcul la somme de trois réels
double somme(double a, double b, double c)
{
    double r;
    r = a + b + c;
    return r;
}
int main()
{
    double x, y, z, resultat;
    cout << "Tapez la valeur de x : ";
    cin >> x;
    cout << "Tapez la valeur de y : ";
    cin >> y;
    cout << "Tapez la valeur de z : ";
    cin >> z;
    // appel de notre fonction somme (double,double)
    resultat = somme(x, y);
    cout << x << " + " << y << " = " << resultat << endl;
    // appel de notre fonction somme (int,int)
    resultat = somme(static_cast<int>(x), static_cast<int>(y));
    cout << static_cast<int>(x) << " + " << static_cast<int>(y) << " = " << resultat << endl;
    // appel de notre fonction somme (double, double, double)
    resultat = somme(x, y, z);
    cout << x << " + " << y << " + " << z << " = " << resultat << endl;
    // appel de notre fonction somme (double, double, double)
    resultat = somme(static_cast<int>(x), static_cast<int>(y), static_cast<int>(z));
    cout << static_cast<int>(x) << " + " << static_cast<int>(y) << " + " << static_cast<int>(z)
         << " = " << resultat << endl;
    return 0;
}
