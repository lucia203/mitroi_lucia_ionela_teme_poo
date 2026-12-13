#include <iostream>
#include <string>

using namespace std;

class SalaSport {
private:
    const int id;
    string denumire;
    int nrAparate;
    float* preturiAbonamente;

public:
    static int nrSali;

    SalaSport() : id(++nrSali) {
        this->denumire = "Sala Default";
        this->nrAparate = 0;
        this->preturiAbonamente = nullptr;
    }

    SalaSport(int idSala, string den, int nrAp, const float* preturi) : id(idSala) {
        this->denumire = den;
        this->nrAparate = (nrAp > 0) ? nrAp : 0;

        if (this->nrAparate > 0 && preturi != nullptr) {
            this->preturiAbonamente = new float[this->nrAparate];
            for (int i = 0; i < this->nrAparate; i++) {
                this->preturiAbonamente[i] = preturi[i];
            }
        } else {
            this->preturiAbonamente = nullptr;
            this->nrAparate = 0;
        }
        nrSali++;
    }

    int getNrAparate() {
        return this->nrAparate;
    }

    void setNrAparate(int nrNou) {
        if (nrNou >= 0) {
            this->nrAparate = nrNou;
        } else {
            throw "Numarul de aparate nu poate fi negativ!";
        }
    }

    float* getPreturiAbonamente() {
        if (this->preturiAbonamente == nullptr || this->nrAparate <= 0) {
            return nullptr;
        }
        float* copie = new float[this->nrAparate];
        for (int i = 0; i < this->nrAparate; i++) {
            copie[i] = this->preturiAbonamente[i];
        }
        return copie;
    }

    void setPreturiAbonamente(const float* preturiNoi, int nrNou) {
        setNrAparate(nrNou);

        if (this->preturiAbonamente != nullptr) {
            delete[] this->preturiAbonamente;
            this->preturiAbonamente = nullptr;
        }

        if (this->nrAparate > 0 && preturiNoi != nullptr) {
            this->preturiAbonamente = new float[this->nrAparate];
            for (int i = 0; i < this->nrAparate; i++) {
                this->preturiAbonamente[i] = preturiNoi[i];
            }
        }
    }

    void afisare() {
        cout << "\nId: " << this->id
             << "\nDenumire: " << this->denumire
             << "\nNr aparate: " << this->nrAparate;

        if (this->nrAparate > 0 && this->preturiAbonamente != nullptr) {
            cout << "\nPreturi abonamente: ";
            for (int i = 0; i < this->nrAparate; i++) {
                cout << this->preturiAbonamente[i] << " lei";
                if (i < this->nrAparate - 1) cout << ", ";
            }
        }
        cout << endl;
    }

    ~SalaSport() {
        if (this->preturiAbonamente != nullptr) {
            delete[] this->preturiAbonamente;
            this->preturiAbonamente = nullptr;
        }
    }
};

int SalaSport::nrSali = 0;

int main() {
    SalaSport s1;
    s1.afisare();

    try {
        s1.setNrAparate(15);
    } catch (const char* msg) {
        cout << "\nEroare: " << msg << endl;
    }

    float preturiInit[2] = { 150.0f, 220.0f };
    SalaSport s2(5, "Titan Gym", 2, preturiInit);
    s2.afisare();

    float* pCopie = s2.getPreturiAbonamente();
    if (pCopie != nullptr) {
        cout << "\nPrimul abonament din copie: " << pCopie[0] << " lei\n";
        delete[] pCopie;
    }

    return 0;
}
