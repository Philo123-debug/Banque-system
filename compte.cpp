#include <iostream>
#include <string>
#include <windows.h>
#include <iomanip>
#include <chrono>
#include <time.h>
#include <thread>
#include <random>
#include <ostream>
#include <shellapi.h>
#include <limits>
#include "compte.hpp"
using namespace std;
void espace(string espace, int couleur) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, couleur);
    cout << "                           \\========================*\\" << espace << "/* ========================/" << endl;
    SetConsoleTextAttribute(h, 15);
}

void erreur(int codeerreur) {
    system("cls");
    espace("ERREUR", 12);
    cout << "                                                     Erreur " << codeerreur << endl;
    espace("ERREUR", 12);
    this_thread::sleep_for(chrono::seconds(2));
    system("cls");
}

void menu() {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, 2);
    cout << "                                    =================================================" << endl
        << "                                                      \\*LAMA BANK*/" << endl
        << "                                    =================================================" << endl;
    SetConsoleTextAttribute(h, 15);
    cout << "                                    1 - Création d'un compte" << endl
        << "                                    2 - Connexion client" << endl
        << "                                    3 - Panel Admin" << endl
        << "                                    4 - Trouver mon identifiant" << endl;
    cout << "                                    \nchoix 1/2/3 : ";
}
void money(double money) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (money < 20) {
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        SetConsoleTextAttribute(h, 12);
        cout << fixed << setprecision(0) <<"                                     Solde actuel : " << money << "€" << endl;
        SetConsoleTextAttribute(h, 15);
    }
    else if (money < 200) {
        SetConsoleTextAttribute(h, 14);
        cout << fixed << setprecision(0) << "                                     Solde actuel : " << money << "€" << endl;
        SetConsoleTextAttribute(h, 15);
    }
    else {
        SetConsoleTextAttribute(h, 2);
        cout << fixed << setprecision(0) << "                                     Solde actuel : " << money << "€" << endl;
        SetConsoleTextAttribute(h, 15);
    }
}
string verifesp(string one) {
    if (cin.fail()) {
        cin.clear();
        cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        erreur(102);
        return "erre_detected";
    }
    else if (one.find(' ') != std::string::npos) {
        erreur(102);
        return "esp_detected";
    }
    else { return "nodetected"; }
}
/*
=====================================
|           CLASSE COMPTE           |
=====================================
*/
/*
compte::compte(double argent, int id, std::string mdp, std::string name, std::string family) {
    m_argent = argent;
    m_id = id;
    m_mdp = mdp;
    m_name = name;
    m_family = family;
}
*/
void compte::espace_client() {
    system("cls");
    espace("Espace client", 2);
    cout << "                                     Bievenue " << m_name << " sur votre espace client" << endl;
    money(m_argent);
    cout << "                                     1- Envoyer de l'argent" << endl
         << "                                     2- Configurer votre compte" << endl
         << "                                     3- Déconexion" << endl;
}
void compte::espace_config() {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    espace("CONFIGURATION", 2);

    cout << "                                     Prénom : ";
    SetConsoleTextAttribute(h, 2);
    cout << m_name << endl;
    SetConsoleTextAttribute(h, 15);

    cout << "                                     Nom de famille :  ";
    SetConsoleTextAttribute(h, 2);
    cout << m_family << endl;
    SetConsoleTextAttribute(h, 15);

    cout << "                                     ID : ";
    SetConsoleTextAttribute(h, 2);
    cout << m_id << endl;
    SetConsoleTextAttribute(h, 15);
    cout << "                                1- Changer le prénom" << endl
        << "                                2- Changer le nom de famille" << endl
        << "                                3- Changer le mots de passe" << endl
        << "                                4- Exit" << endl
        << "choix 1 / 2 / 3 / 4 : ";
}
void rg(string msg) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, 12);
    cout << "                                    /!\\ " << msg << endl;
    SetConsoleTextAttribute(h, 15);
}
// set
void compte::set_argent(double argent) {
    m_argent = argent;
}
void compte::set_id(int id) {
    m_id = id;
}
void compte::set_mdp(std::string mdp) {
    m_mdp = mdp;
}
void compte::set_name(std::string name) {
    m_name = name;
}
void compte::set_family(std::string family) {
    m_family = family;
}

// get
double compte::get_argent() {
    return m_argent;
}
int compte::get_id() {
    return m_id;
}
// A METTRE EN PRIVATE ==>
std::string compte::get_mdp() {
    return m_mdp;
}
std::string compte::get_name() {
    return m_name;
}
std::string compte::get_family() {
    return m_family;
}