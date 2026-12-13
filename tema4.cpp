#include <iostream>
#include <string>

using namespace std;

enum TipCamera { STANDARD = 1, DELUXE = 2, APARTAMENT = 3 };

class Pensiune {
private:
    const int id;
    string denumire;
    TipCamera tipCamera;
    int nrCamere;
    float* tarifePeNoapte;

public:
    static int nrPensiuni;

    Pensiune() : id(++nrPensiuni) {
        this->denumire = "Pensiune Default";
        this->tipCamera = STANDARD;
        this->nrCamere = 0;
        this->tarifePeNoapte = nullptr;
    }

    Pensiune(int idPens, string den, TipCamera tip, int nrC, const float* tarife) : id(idPens) {
        this->denumire = den;
        this->tipCamera = tip;
        this->nrCamere = (nrC > 0) ? nrC : 0;

        if (this->nrCamere > 0 && tarife != nullptr) {
            this->tarifePeNoapte = new float[this->nrCamere];
            for (int i = 0; i < this->nrCamere; i++) {
                this->tarifePeNoapte[i] = tarife[i];
            }
        } else {
            this->tarifePeNoapte = nullptr;
            this->nrCamere = 0;
        }
        nrPensiuni++;
    }

    Pensiune(const Pensiune& p) : id(++nrPensiuni) {
        this->denumire = p.denumire;
        this->tipCamera = p.tipCamera;
        this->nrCamere = p.nrCamere;

        if (p.tarifePeNoapte != nullptr && p.nrCamere > 0) {
            this->tarifePeNoapte = new float[p.nrCamere];
            for (int i = 0; i < p.nrCamere; i++) {
                this->tarifePeNoapte[i] = p.tarifePeNoapte[i];
            }
        } else {
            this->tarifePeNoapte = nullptr;
        }
    }

    Pensiune& operator=(const Pensiune& p) {
        if (this != &p) {
            if (this->tarifePeNoapte != nullptr) {
                delete[] this->tarifePeNoapte;
                this->tarifePeNoapte = nullptr;
            }

            this->denumire = p.denumire;
            this->tipCamera = p.tipCamera;
            this->nrCamere = p.nrCamere;

            if (p.tarifePeNoapte != nullptr && p.nrCamere > 0) {
                this->tarifePeNoapte = new float[p.nrCamere];
                for (int i = 0; i < p.nrCamere; i++) {
                    this->tarifePeNoapte[i] = p.tarifePeNoapte[i];
                }
            } else {
                this->tarifePeNoapte = nullptr;
            }
        }
        return *this;
    }

    void afisare() {
        cout << "\nId: " << this->id
             << "\nDenumire: " << this->denumire
             << "\nTip camera: ";
        if (this->tipCamera == STANDARD) cout << "STANDARD";
        else if (this->tipCamera == DELUXE) cout << "DELUXE";
        else cout << "APARTAMENT";

        cout << "\nNr camere: " << this->nrCamere;
        if (this->nrCamere > 0 && this->tarifePeNoapte != nullptr) {
            cout << "\nTarife/noapte: ";
            for (int i = 0; i < this->nrCamere; i++) {
                cout << this->tarifePeNoapte[i] << " lei";
                if (i < this->nrCamere - 1) cout << ", ";
            }
        }
        cout << endl;
    }

    ~Pensiune() {
        if (this->tarifePeNoapte != nullptr) {
            delete[] this->tarifePeNoapte;
            this->tarifePeNoapte = nullptr;
        }
    }
};

int Pensiune::nrPensiuni = 0;

int main() {
    float tarifeInit[3] = { 180.0f, 240.0f, 350.0f };

    Pensiune p1;
    Pensiune p2(12, "Casa Muntelui", DELUXE, 3, tarifeInit);

    Pensiune p3 = p2;
    p1 = p2;          

    p1.afisare();
    p2.afisare();
    p3.afisare();

    return 0;
}
