#include <iostream>
#include <string>

using namespace std;

enum CategorieProdus { ALIMENTARE = 1, BAUTURI = 2, DIVERSE = 3 };

class Magazin {
private:
    const int id;
    string denumire;
    CategorieProdus categorie;
    float buget;
    int nrRaioane;
    float* vanzariPeRaion;

public:
    static int nrMagazine;

    Magazin() : id(++nrMagazine) {
        this->denumire = "Magazin Default";
        this->categorie = ALIMENTARE;
        this->buget = 0.0f;
        this->nrRaioane = 0;
        this->vanzariPeRaion = nullptr;
    }

    Magazin(int idMag, string den, CategorieProdus cat, float bug, int nrR, const float* vanzari) : id(idMag) {
        this->denumire = den;
        this->categorie = cat;
        this->buget = bug;
        this->nrRaioane = (nrR > 0) ? nrR : 0;

        if (this->nrRaioane > 0 && vanzari != nullptr) {
            this->vanzariPeRaion = new float[this->nrRaioane];
            for (int i = 0; i < this->nrRaioane; i++) {
                this->vanzariPeRaion[i] = vanzari[i];
            }
        } else {
            this->vanzariPeRaion = nullptr;
            this->nrRaioane = 0;
        }
        nrMagazine++;
    }

    Magazin(const Magazin& m) : id(++nrMagazine) {
        this->denumire = m.denumire;
        this->categorie = m.categorie;
        this->buget = m.buget;
        this->nrRaioane = m.nrRaioane;

        if (m.vanzariPeRaion != nullptr && m.nrRaioane > 0) {
            this->vanzariPeRaion = new float[m.nrRaioane];
            for (int i = 0; i < m.nrRaioane; i++) {
                this->vanzariPeRaion[i] = m.vanzariPeRaion[i];
            }
        } else {
            this->vanzariPeRaion = nullptr;
        }
    }

    Magazin& operator=(const Magazin& m) {
        if (this != &m) {
            if (this->vanzariPeRaion != nullptr) {
                delete[] this->vanzariPeRaion;
                this->vanzariPeRaion = nullptr;
            }

            this->denumire = m.denumire;
            this->categorie = m.categorie;
            this->buget = m.buget;
            this->nrRaioane = m.nrRaioane;

            if (m.vanzariPeRaion != nullptr && m.nrRaioane > 0) {
                this->vanzariPeRaion = new float[m.nrRaioane];
                for (int i = 0; i < m.nrRaioane; i++) {
                    this->vanzariPeRaion[i] = m.vanzariPeRaion[i];
                }
            } else {
                this->vanzariPeRaion = nullptr;
            }
        }
        return *this;
    }

    Magazin operator++(int) {
        Magazin copie = *this;
        this->buget++;
        return copie;
    }

    Magazin& operator++() {
        this->buget++;
        return *this;
    }

    explicit operator int() {
        return this->nrRaioane;
    }

    friend ostream& operator<<(ostream& out, const Magazin& m) {
        out << "\nId: " << m.id
            << "\nDenumire: " << m.denumire
            << "\nBuget: " << m.buget
            << "\nNr raioane: " << m.nrRaioane;

        if (m.nrRaioane > 0 && m.vanzariPeRaion != nullptr) {
            out << "\nVanzari pe raion: ";
            for (int i = 0; i < m.nrRaioane; i++) {
                out << m.vanzariPeRaion[i];
                if (i < m.nrRaioane - 1) out << ", ";
            }
        }
        out << endl;
        return out;
    }

    friend istream& operator>>(istream& in, Magazin& m) {
        cout << "\nDenumire: ";
        in >> m.denumire;

        cout << "\nBuget: ";
        in >> m.buget;

        int cat;
        cout << "\nCategorie (1 - ALIMENTARE, 2 - BAUTURI, 3 - DIVERSE): ";
        in >> cat;
        if (cat == 1) m.categorie = ALIMENTARE;
        else if (cat == 2) m.categorie = BAUTURI;
        else m.categorie = DIVERSE;

        cout << "\nNr raioane: ";
        in >> m.nrRaioane;

        if (m.vanzariPeRaion != nullptr) {
            delete[] m.vanzariPeRaion;
            m.vanzariPeRaion = nullptr;
        }

        if (m.nrRaioane > 0) {
            m.vanzariPeRaion = new float[m.nrRaioane];
            for (int i = 0; i < m.nrRaioane; i++) {
                cout << "\nvanzariPeRaion[" << i << "]: ";
                in >> m.vanzariPeRaion[i];
            }
        } else {
            m.nrRaioane = 0;
            m.vanzariPeRaion = nullptr;
        }
        return in;
    }

    ~Magazin() {
        if (this->vanzariPeRaion != nullptr) {
            delete[] this->vanzariPeRaion;
            this->vanzariPeRaion = nullptr;
        }
    }
};

int Magazin::nrMagazine = 0;

int main() {
    float vanzariInit[2] = { 1200.5f, 980.0f };
    Magazin m1;
    Magazin m2(4, "Piata Romana Market", BAUTURI, 5000.0f, 2, vanzariInit);

    Magazin m3 = m1++;
    Magazin m4 = ++m2;

    cout << m1 << m2 << m3 << m4;
    cout << "\nNumar raioane m2 (cast): " << (int)m2 << endl;

    return 0;
}
