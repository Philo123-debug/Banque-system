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
#include <fstream>
#include "compte.hpp"
using namespace std;
/*
0 = Noir
1 = Bleu
2 = Vert
3 = Cyan
4 = Rouge
5 = Magenta
6 = Marron
7 = Gris clair
8 = Gris foncé
9 = Bleu clair
10 = Vert clair
11 = Cyan clair
12 = Rouge clair
13 = Magenta clair
14 = Jaune
15 = Blanc
*/
int main() {
	// texte
	// HWND console = GetConsoleWindow();
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	random_device rd{};
	/*
	=====================================
	|             VARIABLE              |
	=====================================
	*/

	int choix;
	double argent;
	int id;
	string mdp;
	string name;
	string family;
	int compteur = 0;
	int match;
	int i;
	bool matchs;
	bool matchs2 = false;
	bool matchs3 = false;
	bool case3 = false;
	int matchs4;
	bool matchs5 = false;
	bool matchs6 = false;
	int dest;
	double send;
	int const intmax = 2147483647;
	int config;
	string temp;
	string erreur2;
	string instance;

	/*
	=====================================
	|         tableau dynamique         |
	=====================================
	*/

	int const taille = 99;
	compte comptes[taille];

	/*
	=====================================
	|       initialisation data         |
	=====================================
	*/
	ifstream ligne("data.txt");

	for (int ii = 0; ii < taille; ii++)
	{
		if (!ligne) {
			break;
		}
		getline(ligne, instance);
		if (instance == "0") {
			break;
		}
		id = stoi(instance);
		getline(ligne, instance);
		name = instance;
		getline(ligne, instance);
		family = instance;
		getline(ligne, instance);
		argent = stod(instance);
		getline(ligne, instance);
		mdp = instance;
		comptes[ii].set_id(id);
		comptes[ii].set_name(name);
		comptes[ii].set_family(family);
		comptes[ii].set_argent(argent);
		comptes[ii].set_mdp(mdp);
		compteur++;
	}
	ligne.close();
	/*
	=====================================
	|                MAIN               |
	=====================================
	*/

	while (true) {
		system("cls");
		menu();
		while (true) {
			cin >> choix;
			if (cin.fail())
			{
				cout << "tu ne peut utiliser que des nombres entiers" << endl;
				cin.clear();
				cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
			}
			else { break; }
		}

		switch (choix) {

		case 1: {
			// initialisation de l'instance *==>
			system("cls");
			espace("création de compte", 2);
			do {
				cout << "                                    donner votre prénom : ";
				matchs = true;
				cin >> name;
				for (int i = 0; i < taille; i++)
				{
					if (comptes[i].get_name() == name) {
						system("cls");
						espace("création de compte", 2);
						rg("ce préonom est déjà utiliser");
						matchs = false;
					}
				}

			} while (matchs == false);

			cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
			system("cls");
			espace("création de compte", 2);
			cout << "                                    Donner votre nom de famille : ";
			getline(cin, family);
			while (true){
				system("cls");
				espace("création de compte", 2);
				rg("aucun n'espace n'ai toléré");
				// cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
				cout << "                                    Définisser un mots de passe : ";
				getline(cin, mdp);
				// bloc de vérification d'erreur (pouvant être réutilisé) ==>
				erreur2 = verifesp(mdp);
				if (erreur2 != "nodetected") {
					cout << erreur2;
				}
				else { break; }
			}

			system("cls");
			espace("création de compte", 2);
			cout << "                                    Premier virement : ";
			cin >> argent;
			
			id = rd() / 4;
			while (id > intmax) {
				id /= 2;
			}
			comptes[compteur].set_id(id);
			comptes[compteur].set_name(name);
			comptes[compteur].set_family(family);
			comptes[compteur].set_argent(argent);
			comptes[compteur].set_mdp(mdp);
			ofstream fichier;
			fichier.open("data.txt");
			for (int ii = 0; ii < taille; ii++)
			{
				fichier << comptes[ii].get_id() << "\n"
					<< comptes[ii].get_name() << "\n"
					<< comptes[ii].get_family() << "\n"
					<< fixed << setprecision(0) << comptes[ii].get_argent() << "\n"
					<< comptes[ii].get_mdp() << "\n";

			}
			fichier.close();
			cout << "                                    Félicitation " << name << ", votre compte a bien été crée" << endl;
			cout << "                                    votre identifiant est : " << id;
			this_thread::sleep_for(chrono::seconds(5));
			compteur++;
			system("cls");
			break;
		}

		case 2: {
			system("cls");
			espace("CONNEXIONS", 2);
			do
			{
				
				while(true)
				{

					cout << "                                    entrer votre identifiant : ";
					cin >> id;
					if (cin.fail()) {
						cin.clear();
						cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
						erreur(101);
					}
					else { break; }
				}

				for (int ii = 0; ii < taille; ii++)
				{
					if (comptes[ii].get_id() == id) {
						match = comptes[ii].get_id();
						i = ii;
						matchs2 = true;
						break;
					}
				}
				if (matchs2 != true) {
					system("cls");
					espace("CONNEXIONS", 2);
					rg("Aucun ID trouvée, refaite un éssaie");
				}
			} while (matchs2 != true );

			system("cls");
			espace("CONNEXIONS", 2);
			while (true) {
				cout << "                                    Entrer votre mots de passe : ";
				cin >> mdp;
				if (mdp != comptes[i].get_mdp()) {
					system("cls");
					espace("CONNEXIONS", 2);
					rg("Mots de passe incorect");
				}
				else { break; }
			}
			while(true)
			{

				system("cls");
				espace("CONNEXIONS", 2);
				comptes[i].espace_client();
				while (true)
				{

					cout << "                                     votre choix 1/2/3 : ";
					cin >> choix;
					if (cin.fail()) {
						cin.clear();
						cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
					}
					else { break; }
				}
				// deuxième switch ==>
				switch (choix) {
				case 1: {
					system("cls");
					espace("ENVOIE D'ARGENT", 2);
					do
					{
						cout << "                                     ID du destinataire : ";
						cin >> dest;
						for (int ii = 0; ii < taille; ii++)
						{
							match = comptes[ii].get_id();
							if (match == dest) {
								matchs3 = true;
								matchs4 = ii;
								break;
							}
						}
						if (match != dest) {
							system("cls");
							espace("ENVOIE D'ARGENT", 2);
							rg("Aucun ID trouvée, refaite un éssaie");

						}
					} while (matchs3 != true);
					system("cls");
					espace("ENVOIE D'ARGENT", 2);
					do
					{
						cout << "                                     Somme a envoyer : ";
						cin >> send;

						if (comptes[i].get_argent() < send) {
							system("cls");
							espace("ENVOIE D'ARGENT", 2);
							rg("Vous n'avez pas assez d'argents pour faire le virement");
						}
					} while (comptes[i].get_argent() < send);
					comptes[i].set_argent(comptes[i].get_argent() - send);
					comptes[matchs4].set_argent(comptes[matchs4].get_argent() + send);
					ofstream fichier;
					fichier.open("data.txt");
					for (int ii = 0; ii < taille; ii++)
					{
						fichier << comptes[ii].get_id() << "\n"
							<< comptes[ii].get_name() << "\n"
							<< comptes[ii].get_family() << "\n"
							<< comptes[ii].get_argent() << "\n"
							<< comptes[ii].get_mdp() << "\n";

					}
					fichier.close();
					break;
				}
				case 2: {
					/*
					=====================================
					|           SWITCH CONFIG           |
					=====================================
					*/
					while (true) {
						system("cls");
						comptes[i].espace_config();
						cin >> config;
						switch (config) {
							{
						case 1:
							system("cls");
							espace("NAME CHANGER", 2);
							do {
								cout << "                                    donner votre nouveau prénom : ";
								matchs = true;
								cin >> name;
								for (int i = 0; i < taille; i++)
								{
									if (comptes[i].get_name() == name) {
										system("cls");
										espace("NAME CHANGER", 2);
										rg("ce préonom est déjà utiliser");
										matchs = false;
									}
								}

							} while (matchs == false);
							comptes[i].set_name(name);
							ofstream fichier1;
							fichier1.open("data.txt");
							for (int ii = 0; ii < taille; ii++)
							{
								fichier1 << comptes[ii].get_id() << "\n"
									<< comptes[ii].get_name() << "\n"
									<< comptes[ii].get_family() << "\n"
									<< comptes[ii].get_argent() << "\n"
									<< comptes[ii].get_mdp() << "\n";

							}
							fichier1.close();
							break;
							}
						case 2: {
							system("cls");
							espace("FAMILY CHANGER", 2);
							do{
								matchs6 = true;
								cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
								cout << "                                    donner votre nouveau nom de famille : ";
								getline(cin, family);
								for (int ii = 0; ii < taille; ii++)
								{
									if (comptes[ii].get_family() == family) {
										matchs6 = false;
										break;
									}
								}
							} while (matchs6 != true);
							comptes[i].set_family(family);
							ofstream fichier1;
							fichier1.open("data.txt");
							for (int ii = 0; ii < taille; ii++)
							{
								fichier1 << comptes[ii].get_id() << "\n"
									<< comptes[ii].get_name() << "\n"
									<< comptes[ii].get_family() << "\n"
									<< comptes[ii].get_argent() << "\n"
									<< comptes[ii].get_mdp() << "\n";

							}
							fichier1.close();
							break;
						}
						case 3:
							system("cls");
							espace("MDP CHANGER", 2);
							while (true) {
								while (true) {
									// cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
									cout << "                                     Taper votre ancien mots de passe : ";
									getline(cin >> ws, mdp);
									erreur2 = verifesp(mdp);
									if (erreur2 != "nodetected") {
										cout << erreur2;
										system("cls");
										espace("MDP CHANGER", 2);
									}
									else { break; }
								}
								if (comptes[i].get_mdp() == mdp) {
									// cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
									break;
								}
								else {
									system("cls");
									espace("MDP CHANGER", 2);
									rg("Le mots de passe est incorect");
								}
							}
							
							while (true) {
								system("cls");
								espace("MDP CHANGER", 2);
								cout << "                                     Taper votre nouveau mots de passe : ";
								getline(cin, mdp);
								erreur2 = verifesp(mdp);
								if (erreur2 != "nodetected") {
									cout << erreur2;
								}
								else { break; }
							}
							comptes[i].set_mdp(mdp);
							ofstream fichier;
							fichier.open("data.txt");
							for (int ii = 0; ii < taille; ii++)
							{
								fichier << comptes[ii].get_id() << "\n"
									<< comptes[ii].get_name() << "\n"
									<< comptes[ii].get_family() << "\n"
									<< comptes[ii].get_argent() << "\n"
									<< comptes[ii].get_mdp() << "\n";

							}
							fichier.close();
							break;

						}
						if (config == 4) { break; }
					}
				break;
				}
				case 3: {
					case3 = true;
					system("cls");
					break;
				}
				}
				// this_thread::sleep_for(chrono::seconds(5));
				if (case3 == true) { break; }
			}

			break;
		}
		case 3: {

			break;
		}
		case 4: {
					/*
					=====================================
					|       Vérifications de nom        |
					=====================================
					*/
			system("cls");
			espace("ID CHECK", 2);
			do {
				cout << "                                     Entrer votre prénom : ";
				cin >> name;
				for (int ii = 0; ii < taille; ii++)
				{
					if (comptes[ii].get_name() == name) {
						id = comptes[ii].get_id();
						mdp = comptes[ii].get_mdp();
						matchs5 = true;
						i = ii;
						break;
					}
					else { matchs5 = false; }
				}
				if (matchs5 == false) {
					system("cls");
					espace("ID CHECK", 2);
					rg("Aucun compte avec ce nom, veuiller retenter !!");
				}
			} while (matchs5 != true);
					/*
					=====================================
					|       Vérifications de mdp        |
					=====================================
					*/
			system("cls");
			espace("ID CHECK", 2);
			matchs5 = false;
			do{
				cout << "                                     Taper le mots de passe : ";
				cin >> temp;
				if (temp != mdp) {
					rg("Mauvais mots de passe, refaite une tentative !!");
				}
			} while (temp != mdp);
			cout << "                                     Votre identifiant est " << comptes[i].get_id() << endl
				<< "continuer (O/N) : ";
			cin >> temp;
			break;
		}
			  system("cls");
		}
	}
}