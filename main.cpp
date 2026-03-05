#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class Rezervare {
protected:
    string numeClient;
    string dataOra;
    int nrPersoane;

public:
    Rezervare(string n, string d, int p) {
        numeClient = n;
        dataOra = d;
        nrPersoane = p;
    }

    virtual double calculeazaPret() = 0;

    virtual void afiseaza() {
        cout << numeClient << " "
            << dataOra << " "
            << nrPersoane << " persoane ";
    }

    virtual ~Rezervare() {}
};

class RezervareZilnica : public Rezervare {
public:
    RezervareZilnica(string n, string d, int p)
        : Rezervare(n, d, p) {
    }

    double calculeazaPret() {
        if (nrPersoane <= 2)
            return 50;
        return 50 + (nrPersoane - 2) * 20;
    }
};

class RezervareEveniment : public Rezervare {
public:
    RezervareEveniment(string n, string d, int p)
        : Rezervare(n, d, p) {
    }

    double calculeazaPret() {
        return 200;
    }
};

class RezervareGrupMare : public Rezervare {
public:
    RezervareGrupMare(string n, string d, int p)
        : Rezervare(n, d, p) {
    }

    double calculeazaPret() {
        if (nrPersoane <= 20)
            return 500;
        return 500 + (nrPersoane - 20) * 10;
    }
};

class RezervareVIP : public Rezervare {
public:
    RezervareVIP(string n, string d, int p)
        : Rezervare(n, d, p) {
    }

    double calculeazaPret() {
        return 1000;
    }
};

int main() {

    ifstream f("rezervari.txt");

    vector<Rezervare*> rezervari;

    string tip, nume, data;
    int persoane;

    while (f >> tip >> nume >> data >> persoane) {

        if (tip == "Zilnica")
            rezervari.push_back(new RezervareZilnica(nume, data, persoane));

        else if (tip == "Eveniment")
            rezervari.push_back(new RezervareEveniment(nume, data, persoane));

        else if (tip == "GrupMare")
            rezervari.push_back(new RezervareGrupMare(nume, data, persoane));

        else if (tip == "VIP")
            rezervari.push_back(new RezervareVIP(nume, data, persoane));
    }

    cout << "Lista rezervari:\n\n";

    for (auto r : rezervari) {
        r->afiseaza();
        cout << "Pret: " << r->calculeazaPret() << " lei\n";
    }

    return 0;
}