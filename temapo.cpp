#include <iostream>
#include <String>

Imports System.Runtime.InteropServices
Imports System.Runtime.InteropServices.JavaScript.JSType

Using namespace std;

Class Produs {
Private:
	float pret = 0;

Public: 
	Produs() {}

	Produs(float pret) {
		this->pret = pret;
	}

	float getPret() Const {
		Return this -> pret;
	}
};

Class Comanda {
Private: 
	// 1m
	Produs* produse;
	int nrProduse;
	String client;

Public: 
	Comanda(int nrP, string numeClient, float* preturi) {
		this->nrProduse = nrP;
		this->client = numeClient;

		If (nrP > 0 && preturi!= nullptr) {
			this->produse = New Produs[nrP];
			For (int i = 0; i < nrP; i++) {
				this->produse[i] = Produs(preturi[i]);
			}
		}
		Else {
			this->produse = nullptr;
			this->nrProduse = 0;
		}
	}

	Produs& Operator[](int index) {
		If (Index >= 0 && Index < this -> nrProduse && this -> produse!= nullptr) Then {
			Return this -> produse[index];
		}
		Else {
			Throw out_of_range("Index-ul este in afara intervalului!");
		}
	}

	String getClient() const {
		Return this -> client;
	}

	int getNrProduse() const {
		Return this -> nrProduse;
	}

	Comanda(const Comanda& c) {
		this-> nrProduse = c.nrProduse;
		this-> client = c.client;

		If (c.produse!= nullptr && c.nrProduse > 0) Then {
			this-> produse = New Produs[c.nrProduse];
			For (int i = 0; i < c.nrProduse; i++) {
				this-> produse[i] = c.produse[i];
			}
		}
		Else {
			this-> produse = nullptr;
		}
	}

	~Comanda() {
		If (this -> produse!= nullptr) Then {
			delete[] this->produse;
			this-> produse = nullptr;
		}
	}
};

int main() {
	float* preturi = New float[2]{ 120.5F, 45.0F };
	Comanda c1(2, "Andrei", preturi);

	cout << endl << "Pretul primului produs din comanda lui "
		<< c1.getClient() << " este de "
		<< c1[0].getPret() << " lei.";

	delete[] preturi;
	preturi = nullptr;

	Comanda c2 = c1;

	cout << endl << "Pretul pentru al doilea produs din comanda lui "
		<< c2.getClient() << " este de "
		<< c2[1].getPret() << " lei." << endl;

	Return 0;
}