#include <iostream>
#include <string>
#include <fstream>
#include <cstring>

using namespace std;

class Companie {
private:
    string denumire = "Necunoscut";
    char* oras = nullptr;
    int nrAngajati = 0;
    bool esteActiva = true;

public:
    Companie() {}

    Companie(string den, const char* loc, int nrAng, bool activa) {
        this->denumire = den;
        this->nrAngajati = nrAng;
        this->esteActiva = activa;

        if (loc != nullptr) {
            this->oras = new char[strlen(loc) + 1];
            strcpy(this->oras, loc);
        }
    }

    Companie(const Companie& copie) {
        this->denumire = copie.denumire;
        this->nrAngajati = copie.nrAngajati;
        this->esteActiva = copie.esteActiva;

        if (copie.oras != nullptr) {
            this->oras = new char[strlen(copie.oras) + 1];
            strcpy(this->oras, copie.oras);
        } else {
            this->oras = nullptr;
        }
    }

    Companie& operator=(const Companie& copie) {
        if (this != &copie) {
            if (this->oras != nullptr) {
                delete[] this->oras;
                this->oras = nullptr;
            }

            this->denumire = copie.denumire;
            this->nrAngajati = copie.nrAngajati;
            this->esteActiva = copie.esteActiva;

            if (copie.oras != nullptr) {
                this->oras = new char[strlen(copie.oras) + 1];
                strcpy(this->oras, copie.oras);
            } else {
                this->oras = nullptr;
            }
        }
        return *this;
    }

    friend ostream& operator<<(ostream& out, const Companie& c) {
        out << "\nDenumire: " << c.denumire
            << "\nNr angajati: " << c.nrAngajati
            << "\nStare: " << (c.esteActiva ? "Activa" : "Inactiva")
            << "\nOras: " << (c.oras != nullptr ? c.oras : "Default") << endl;
        return out;
    }

    friend ofstream& operator<<(ofstream& outFile, const Companie& c) {
        outFile << c.nrAngajati << "\n"
                << c.denumire << "\n"
                << c.esteActiva << "\n"
                << (c.oras != nullptr ? c.oras : "Default") << "\n";
        return outFile;
    }

    friend ifstream& operator>>(ifstream& inFile, Companie& c) {
        inFile >> c.nrAngajati;
        inFile >> c.denumire;
        inFile >> c.esteActiva;

        if (c.oras != nullptr) {
            delete[] c.oras;
            c.oras = nullptr;
        }

        char buffer[100];
        inFile >> buffer;

        c.oras = new char[strlen(buffer) + 1];
        strcpy(c.oras, buffer);
        return inFile;
    }

    ~Companie() {
        if (this->oras != nullptr) {
            delete[] this->oras;
            this->oras = nullptr;
        }
    }
};

int main() {
    Companie c1("TechNord", "Bucuresti", 45, true);

    ofstream outFile("companie.txt", ios::out);
    if (outFile.is_open()) {
        outFile << c1;
        outFile.close();
    }

    Companie c2;
    ifstream inFile("companie.txt", ios::in);
    if (inFile.is_open()) {
        inFile >> c2;
        inFile.close();
    }

    cout << c1 << c2;
    return 0;
}
