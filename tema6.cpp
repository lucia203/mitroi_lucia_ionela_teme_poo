#include <iostream>
#include <string>

using namespace std;

class Sesiune {
private:
    float taxa = 0.0f;
    string materie = "General";

public:
    Sesiune() {}

    Sesiune(string mat, float tx) {
        this->materie = mat;
        this->taxa = tx;
    }

    float getTaxa() {
        return this->taxa;
    }

    string getMaterie() {
        return this->materie;
    }
};

class Student {
private:
    string nume;
    int nrSesiuni;
    Sesiune* sesiuni;

public:
    Student(string num, int nrS, const string* materii, const float* taxe) {
        this->nume = num;
        this->nrSesiuni = (nrS > 0) ? nrS : 0;

        if (this->nrSesiuni > 0 && materii != nullptr && taxe != nullptr) {
            this->sesiuni = new Sesiune[this->nrSesiuni];
            for (int i = 0; i < this->nrSesiuni; i++) {
                this->sesiuni[i] = Sesiune(materii[i], taxe[i]);
            }
        } else {
            this->sesiuni = nullptr;
            this->nrSesiuni = 0;
        }
    }

    Student(const Student& s) {
        this->nume = s.nume;
        this->nrSesiuni = s.nrSesiuni;

        if (s.sesiuni != nullptr && s.nrSesiuni > 0) {
            this->sesiuni = new Sesiune[s.nrSesiuni];
            for (int i = 0; i < s.nrSesiuni; i++) {
                this->sesiuni[i] = s.sesiuni[i];
            }
        } else {
            this->sesiuni = nullptr;
        }
    }

    Student& operator=(const Student& s) {
        if (this != &s) {
            if (this->sesiuni != nullptr) {
                delete[] this->sesiuni;
                this->sesiuni = nullptr;
            }

            this->nume = s.nume;
            this->nrSesiuni = s.nrSesiuni;

            if (s.sesiuni != nullptr && s.nrSesiuni > 0) {
                this->sesiuni = new Sesiune[s.nrSesiuni];
                for (int i = 0; i < s.nrSesiuni; i++) {
                    this->sesiuni[i] = s.sesiuni[i];
                }
            } else {
                this->sesiuni = nullptr;
            }
        }
        return *this;
    }

    Sesiune& operator[](int index) {
        if (index >= 0 && index < this->nrSesiuni && this->sesiuni != nullptr) {
            return this->sesiuni[index];
        } else {
            throw "Index invalid!";
        }
    }

    string getNume() {
        return this->nume;
    }

    ~Student() {
        if (this->sesiuni != nullptr) {
            delete[] this->sesiuni;
            this->sesiuni = nullptr;
        }
    }
};

int main() {
    string materii[2] = { "POO", "Statistica" };
    float taxe[2] = { 0.0f, 150.0f };

    Student s1("Andrei", 2, materii, taxe);
    Student s2 = s1;

    try {
        cout << "\nStudent: " << s1.getNume()
             << " | Materia 1: " << s1[0].getMaterie()
             << " | Taxa 2: " << s2[1].getTaxa() << endl;
    } catch (const char* msg) {
        cout << "\nEroare: " << msg << endl;
    }

    return 0;
}
