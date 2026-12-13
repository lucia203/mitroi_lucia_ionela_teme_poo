#include <iostream>
#include <string>
#include <exception>

using namespace std;

class EroarePret : public exception {
public:
    EroarePret(const char* mesaj) : exception(mesaj) {}
};

class Curs {
protected:
    const int id;
    string titlu;
    float pret;

public:
    static const float PRET_MINIM;

    Curs() : id(0), titlu("Introducere C++"), pret(100.0f) {}

    Curs(int idC, string t, float p) : id(idC), titlu(t), pret(p) {
        if (pret < PRET_MINIM) {
            throw EroarePret("Pretul cursului este prea mic!");
        }
    }

    virtual void afisare() {
        cout << "\nId: " << this->id
             << "\nTitlu: " << this->titlu
             << "\nPret: " << this->pret << endl;
    }

    virtual float getReducere() = 0;

    virtual ~Curs() {}
};

const float Curs::PRET_MINIM = 10.0f;

class CursReducere : public Curs {
private:
    float procentReducere;

public:
    CursReducere() : Curs(), procentReducere(0.0f) {}

    CursReducere(int idC, string t, float p, float red) : Curs(idC, t, p) {
        this->procentReducere = red;
    }

    void afisare() override {
        this->Curs::afisare();
        cout << "Procent reducere: " << this->procentReducere << "%\n";
    }

    float getReducere() override {
        return this->procentReducere;
    }
};

class CalculBonus {
public:
    virtual float calculeaza(float baza, float bonus) = 0;
    virtual ~CalculBonus() {}
};

class BonusStandard : public CalculBonus {
public:
    float calculeaza(float baza, float bonus) override {
        return baza + bonus;
    }
};

int main() {
    Curs* cursuri[2];
    cursuri[0] = new CursReducere(1, "Programare OOP", 250.0f, 15.0f);
    cursuri[1] = new CursReducere(2, "Baze de date", 300.0f, 20.0f);

    for (int i = 0; i < 2; i++) {
        cursuri[i]->afisare();
        delete cursuri[i];
    }

    CalculBonus* calc = new BonusStandard();
    cout << "\nTotal cu bonus: " << calc->calculeaza(500.0f, 75.0f) << endl;
    delete calc;

    return 0;
}
