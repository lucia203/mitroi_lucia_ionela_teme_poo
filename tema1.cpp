#include <iostream>
#include <string>

using namespace std;

class Biblioteca {
private:
    const int id;
    string denumire;
    int nrCarti;

public:
    static int nrBiblioteci;

    Biblioteca() : id(++nrBiblioteci) {
        this->denumire = "Biblioteca Centrala";
        this->nrCarti = 0;
    }

    Biblioteca(int idBib, string den, int nrC) : id(idBib) {
        this->denumire = den;
        this->nrCarti = nrC;
        nrBiblioteci++;
    }

    void afisare() {
        cout << "\nId: " << this->id
             << "\nDenumire: " << this->denumire
             << "\nNr carti: " << this->nrCarti << endl;
    }
};

int Biblioteca::nrBiblioteci = 0;

int main() {
    Biblioteca b1;
    Biblioteca b2(10, "Biblioteca Municipala", 1200);

    b1.afisare();
    b2.afisare();

    cout << "\nTotal biblioteci create: " << Biblioteca::nrBiblioteci << endl;
    return 0;
}
