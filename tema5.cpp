#include <iostream>
#include <string>

using namespace std;

class Cinema {
private:
    const int id;
    string denumire;
    float pretBilet;
    int nrSali;
    int* locuriPeSala;

public:
    static int nrCinematografe;

    Cinema() : id(++nrCinematografe) {
        this->denumire = "Cinema Default";
        this->pretBilet = 0.0f;
        this->nrSali = 0;
        this->locuriPeSala = nullptr;
    }

    Cinema(int idCin, string den, float pret, int nrS, const int* locuri) : id(idCin) {
        this->denumire = den;
        this->pretBilet = pret;
        this->nrSali = (nrS > 0) ? nrS : 0;

        if (this->nrSali > 0 && locuri != nullptr) {
            this->locuriPeSala = new int[this->nrSali];
            for (int i = 0; i < this->nrSali; i++) {
                this->locuriPeSala[i] = locuri[i];
            }
        } else {
            this->locuriPeSala = nullptr;
            this->nrSali = 0;
        }
        nrCinematografe++;
    }

    Cinema(const Cinema& c) : id(++nrCinematografe) {
        this->denumire = c.denumire;
        this->pretBilet = c.pretBilet;
        this->nrSali = c.nrSali;

        if (c.locuriPeSala != nullptr && c.nrSali > 0) {
            this->locuriPeSala = new int[c.nrSali];
            for (int i = 0; i < c.nrSali; i++) {
                this->locuriPeSala[i] = c.locuriPeSala[i];
            }
        } else {
            this->locuriPeSala = nullptr;
        }
    }

    Cinema& operator=(const Cinema& c) {
        if (this != &c) {
            if (this->locuriPeSala != nullptr) {
                delete[] this->locuriPeSala;
                this->locuriPeSala = nullptr;
            }

            this->denumire = c.denumire;
            this->pretBilet = c.pretBilet;
            this->nrSali = c.nrSali;

            if (c.locuriPeSala != nullptr && c.nrSali > 0) {
                this->locuriPeSala = new int[c.nrSali];
                for (int i = 0; i < c.nrSali; i++) {
                    this->locuriPeSala[i] = c.locuriPeSala[i];
                }
            } else {
                this->locuriPeSala = nullptr;
            }
        }
        return *this;
    }

    bool operator<(const Cinema& c) {
        return this->nrSali < c.nrSali;
    }

    void operator+=(float majorarePret) {
        this->pretBilet += majorarePret;
    }

    bool operator!() {
        return this->pretBilet <= 0.0f;
    }

    int& operator[](int index) {
        if (index >= 0 && index < this->nrSali && this->locuriPeSala != nullptr) {
            return this->locuriPeSala[index];
        } else {
            throw "Index invalid pentru sali!";
        }
    }

    friend ostream& operator<<(ostream& out, const Cinema& c) {
        out << "\nId: " << c.id
            << "\nDenumire: " << c.denumire
            << "\nPret bilet: " << c.pretBilet << " lei"
            << "\nNr sali: " << c.nrSali;

        if (c.nrSali > 0 && c.locuriPeSala != nullptr) {
            out << "\nLocuri pe sala: ";
            for (int i = 0; i < c.nrSali; i++) {
                out << c.locuriPeSala[i];
                if (i < c.nrSali - 1) out << ", ";
            }
        }
        out << endl;
        return out;
    }

    ~Cinema() {
        if (this->locuriPeSala != nullptr) {
            delete[] this->locuriPeSala;
            this->locuriPeSala = nullptr;
        }
    }
};

int Cinema::nrCinematografe = 0;

int main() {
    int locuriInit[2] = { 120, 85 };
    Cinema c1;
    Cinema c2(3, "Cinema City", 28.0f, 2, locuriInit);

    if (!c1) {
        cout << "\nc1 nu are pret de bilet setat inca.\n";
    }

    c1 += 25.0f;
    c2 += 4.5f;

    try {
        c2[0] = 130;
        cout << "\nLocuri in prima sala din c2: " << c2[0] << endl;
    } catch (const char* msg) {
        cout << "\nEroare: " << msg << endl;
    }

    if (c1 < c2) {
        cout << "\nc1 are mai putine sali decat c2.\n";
    }

    cout << c1 << c2;
    return 0;
}
