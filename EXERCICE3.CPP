#include <iostream>
using namespace std;

// Classe de base fournie
class vect
{
protected:
    int nelem;
    int * adr;
public:
    vect(int n);
    ~vect();
    int & operator[](int i);
};

vect::vect(int n) : nelem(n), adr(new int[n]) {}

vect::~vect() { delete[] adr; }

int & vect::operator[](int i) { return adr[i]; }

// Classe dérivée avec gestion correcte de la copie
class vectok : public vect
{
public:
    vectok(int n);
    vectok(const vectok & v);           // Constructeur par recopie
    ~vectok();
    vectok & operator=(const vectok & v); // Opérateur d'affectation
    int taille() const;                  // Fonction membre taille
};

vectok::vectok(int n) : vect(n) {}

vectok::vectok(const vectok & v) : vect(v.nelem)
{
    for (int i = 0; i < nelem; i++)
        adr[i] = v.adr[i];
}

vectok::~vectok() {}

vectok & vectok::operator=(const vectok & v)
{
    if (this != &v) {
        delete[] adr;
        nelem = v.nelem;
        adr = new int[nelem];
        for (int i = 0; i < nelem; i++)
            adr[i] = v.adr[i];
    }
    return *this;
}

int vectok::taille() const { return nelem; }

// Programme d'essai
int main()
{
    vectok v1(3);
    v1[0] = 10; v1[1] = 20; v1[2] = 30;
    
    cout << "v1 : ";
    for (int i = 0; i < v1.taille(); i++)
        cout << v1[i] << " ";
    cout << endl;
    
    vectok v2 = v1;  // Copie
    cout << "v2 (copie de v1) : ";
    for (int i = 0; i < v2.taille(); i++)
        cout << v2[i] << " ";
    cout << endl;
    
    vectok v3(2);
    v3 = v1;  // Affectation
    cout << "v3 (affectation de v1) : ";
    for (int i = 0; i < v3.taille(); i++)
        cout << v3[i] << " ";
    cout << endl;
    
    return 0;
}