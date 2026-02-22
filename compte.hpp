#pragma once

class compte {
private:
	double m_argent = 0;
	int m_id = 0;
	std::string m_mdp;
	std::string m_name;
	std::string m_family;
public:
	// MENU ==>
	void espace_client();
	void espace_config();
	//compte(double argent, int id, std::string mdp, std::string name, std::string family);
	// set ==>
	void set_argent(double argent);
	void set_id(int id);
	void set_mdp(std::string mdp);
	void set_name(std::string name);
	void set_family(std::string family);
	// get ==>
	double get_argent();
	int get_id();
	std::string get_mdp();
	std::string get_name();
	std::string get_family();
	};

void espace(std::string espace, int couleur);
void erreur(int codeerreur);
// void espaceclient(std::string name, std::string namefamily, int id, double argent);
// void espaceadmin(std::string arc1, std::string arc2, std::string arc3, int nb);
void menu();
std::string verifesp(std::string one);
void rg(std::string msg);