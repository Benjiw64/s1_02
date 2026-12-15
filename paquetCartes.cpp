/*
Auteur(s) :   Mathis DUNOGUE, Paul CHEVALIER , Gregoire PINEAU, Benjamin CAPITON, Oihan Aizpurua
Nom du Projet :   Projet C++ → Jeu de cartes
Date : 13/12/2026
Remarque(s) :   Fichier d'implémentation du paquet de cartes
                Chaque primitive vérifie ses pré-conditions : si l'une n'est pas respectée,
                un message d'erreur est affiché et rien n'est modifié (le résultat vaut 0 ou faux).
*/

#include "paquetCartes.h"
#include <iostream>
#include <cstdlib> // pour rand()
using namespace std;

//***********************************************************************************************************************************************************************************
// 			Initialisateurs
//***********************************************************************************************************************************************************************************
void initialiser(PaquetCartes& paquet, unsigned int capaciteMax)
{
	// Vérification des pré-conditions
	if (capaciteMax < 1 || capaciteMax > MAX_CARTES)
	{
		cout << "Erreur initialiser : capacite invalide, elle est ramenee a MAX_CARTES" << endl;
		capaciteMax = MAX_CARTES;
	}

	paquet.capaciteMax = capaciteMax;
	paquet.nbCartes = 0;
	paquet.symboleDos = '#'; // caractère affiché pour une carte face cachée
}

void ajouterFamille(PaquetCartes& paquet, char symbole)
{
	Carte carte; // carte construite puis ajoutée sous le paquet

	// Vérification des pré-conditions
	// (si une pré-condition n'est pas respectée : message d'erreur et rien n'est modifié)
	if (!estInitialise(paquet))
		cout << "Erreur ajouterFamille : paquet non initialise" << endl;
	else if (symbole != 'C' && symbole != 'K' && symbole != 'P' && symbole != 'T')
		cout << "Erreur ajouterFamille : symbole inconnu" << endl;
	else if (paquet.nbCartes + 13 > static_cast<int>(paquet.capaciteMax))
		cout << "Erreur ajouterFamille : pas assez de place pour 13 cartes" << endl;
	else
	{
		for (int valeur = as; valeur <= roi; valeur++)
		{
			carte.numero = static_cast<numCarte>(valeur);
			carte.symbole = symbole;
			carte.visible = false;
			ajouterDessous(paquet, carte);
		}
	}
}

//***********************************************************************************************************************************************************************************
// 			Getters et validité
//***********************************************************************************************************************************************************************************
bool estInitialise(const PaquetCartes& paquet)
{
	// Un paquet initialisé a une capacité entre 1 et MAX_CARTES et pas plus de cartes que sa capacité
	return paquet.capaciteMax >= 1 && paquet.capaciteMax <= MAX_CARTES && paquet.nbCartes <= paquet.capaciteMax;
}

unsigned int getCapaciteMax(const PaquetCartes& paquet)
{
	unsigned int resultat = 0; // 0 si le paquet n'est pas initialisé

	if (!estInitialise(paquet))
		cout << "Erreur getCapaciteMax : paquet non initialise" << endl;
	else
		resultat = paquet.capaciteMax;
	return resultat;
}

unsigned short int getNbCartes(const PaquetCartes& paquet)
{
	unsigned short int resultat = 0; // 0 si le paquet n'est pas initialisé

	if (!estInitialise(paquet))
		cout << "Erreur getNbCartes : paquet non initialise" << endl;
	else
		resultat = paquet.nbCartes;
	return resultat;
}

char getSymboleDos(const PaquetCartes& paquet)
{
	char resultat = '\0'; // caractère nul si le paquet n'est pas initialisé

	if (!estInitialise(paquet))
		cout << "Erreur getSymboleDos : paquet non initialise" << endl;
	else
		resultat = paquet.symboleDos;
	return resultat;
}

bool positionEstValide(const PaquetCartes& paquet, unsigned short int position)
{
	bool resultat = false; // faux si le paquet n'est pas initialisé

	if (!estInitialise(paquet))
		cout << "Erreur positionEstValide : paquet non initialise" << endl;
	else
		resultat = position >= 1 && position <= paquet.nbCartes;
	return resultat;
}

bool positionInsertionEstValide(const PaquetCartes& paquet, unsigned short int position)
{
	bool resultat = false; // faux si le paquet n'est pas initialisé

	if (!estInitialise(paquet))
		cout << "Erreur positionInsertionEstValide : paquet non initialise" << endl;
	else
		resultat = position >= 1 && position <= paquet.nbCartes + 1; // nbCartes + 1 = sous le paquet
	return resultat;
}

//***********************************************************************************************************************************************************************************
// 			Getters et setters des cartes
//***********************************************************************************************************************************************************************************
bool estCarteValide(const Carte& carte)
{
	// Une carte valide a une valeur de as à roi et un symbole parmi 'C', 'K', 'P', 'T'
	return carte.numero >= as && carte.numero <= roi
		&& (carte.symbole == 'C' || carte.symbole == 'K' || carte.symbole == 'P' || carte.symbole == 'T');
}

numCarte getValeurCarte(const Carte& carte)
{
	numCarte resultat = static_cast<numCarte>(0); // 0 si la carte n'est pas valide

	if (!estCarteValide(carte))
		cout << "Erreur getValeurCarte : carte invalide" << endl;
	else
		resultat = carte.numero;
	return resultat;
}

char getEnseigneCarte(const Carte& carte)
{
	char resultat = '\0'; // caractère nul si la carte n'est pas valide

	if (!estCarteValide(carte))
		cout << "Erreur getEnseigneCarte : carte invalide" << endl;
	else
		resultat = carte.symbole;
	return resultat;
}

bool estCarteVisible(const Carte& carte)
{
	bool resultat = false; // faux si la carte n'est pas valide

	if (!estCarteValide(carte))
		cout << "Erreur estCarteVisible : carte invalide" << endl;
	else
		resultat = carte.visible;
	return resultat;
}

void setVisibiliteCarte(Carte& carte, bool estVisible)
{
	if (!estCarteValide(carte))
		cout << "Erreur setVisibiliteCarte : carte invalide" << endl;
	else
		carte.visible = estVisible;
}

//***********************************************************************************************************************************************************************************
// 			Observateurs globaux & comptages
//***********************************************************************************************************************************************************************************
bool estVide(const PaquetCartes& paquet)
{
	bool resultat = false; // faux si le paquet n'est pas initialisé

	if (!estInitialise(paquet))
		cout << "Erreur estVide : paquet non initialise" << endl;
	else
		resultat = paquet.nbCartes == 0;
	return resultat;
}

bool estPlein(const PaquetCartes& paquet)
{
	bool resultat = false; // faux si le paquet n'est pas initialisé

	if (!estInitialise(paquet))
		cout << "Erreur estPlein : paquet non initialise" << endl;
	else
		resultat = paquet.nbCartes == paquet.capaciteMax; // capaciteMax et non MAX_CARTES (ex : paquet de 32 cartes)
	return resultat;
}

unsigned int compterCartesEnseigne(const PaquetCartes& paquet, char symbole)
{
	unsigned int compteur = 0; // reste à 0 si le paquet n'est pas initialisé

	if (!estInitialise(paquet))
		cout << "Erreur compterCartesEnseigne : paquet non initialise" << endl;
	else
	{
		// Les cartes utiles sont de cartes[0] à cartes[nbCartes - 1]
		for (unsigned short int i = 0; i < paquet.nbCartes; i++)
		{
			if (paquet.cartes[i].symbole == symbole)
				compteur++;
		}
	}
	return compteur;
}

unsigned int compterCartesValeur(const PaquetCartes& paquet, numCarte valeur)
{
	unsigned int compteur = 0; // reste à 0 si le paquet n'est pas initialisé

	if (!estInitialise(paquet))
		cout << "Erreur compterCartesValeur : paquet non initialise" << endl;
	else
	{
		for (unsigned short int i = 0; i < paquet.nbCartes; i++)
		{
			if (paquet.cartes[i].numero == valeur)
				compteur++;
		}
	}
	return compteur;
}

unsigned int sommeValeurs(const PaquetCartes& paquet)
{
	unsigned int somme = 0; // reste à 0 si le paquet n'est pas initialisé

	if (!estInitialise(paquet))
		cout << "Erreur sommeValeurs : paquet non initialise" << endl;
	else
	{
		for (unsigned short int i = 0; i < paquet.nbCartes; i++)
		{
			somme += static_cast<unsigned int>(paquet.cartes[i].numero); // as = 1 ... roi = 13
		}
	}
	return somme;
}

//***********************************************************************************************************************************************************************************
// 			Modificateurs
//***********************************************************************************************************************************************************************************
void vider(PaquetCartes& paquet)
{
	if (!estInitialise(paquet))
		cout << "Erreur vider : paquet non initialise" << endl;
	else
		paquet.nbCartes = 0; // capaciteMax et symboleDos sont conservés
}

void visibiliserTout(PaquetCartes& paquet)
{
	if (!estInitialise(paquet))
		cout << "Erreur visibiliserTout : paquet non initialise" << endl;
	else
	{
		for (unsigned short int i = 0; i < paquet.nbCartes; i++)
		{
			setVisibiliteCarte(paquet.cartes[i], true);
		}
	}
}

void cacherTout(PaquetCartes& paquet)
{
	if (!estInitialise(paquet))
		cout << "Erreur cacherTout : paquet non initialise" << endl;
	else
	{
		for (unsigned short int i = 0; i < paquet.nbCartes; i++)
		{
			setVisibiliteCarte(paquet.cartes[i], false);
		}
	}
}

void echangerCartes(PaquetCartes& paquet, unsigned short int pos1, unsigned short int pos2)
{
	Carte temporaire; // sauvegarde de la carte en pos1 pendant l'échange

	// Vérification des pré-conditions
	// (si une pré-condition n'est pas respectée : message d'erreur et rien n'est modifié)
	if (!estInitialise(paquet))
		cout << "Erreur echangerCartes : paquet non initialise" << endl;
	else if (!positionEstValide(paquet, pos1) || !positionEstValide(paquet, pos2))
		cout << "Erreur echangerCartes : position invalide" << endl;
	else
	{
		// La carte en position p est à l'indice p - 1
		temporaire = paquet.cartes[pos1 - 1];
		paquet.cartes[pos1 - 1] = paquet.cartes[pos2 - 1];
		paquet.cartes[pos2 - 1] = temporaire;
	}
}

void melanger(PaquetCartes& paquet)
{
	// Modèle algorithmique : algorithme de Fisher-Yates (permutation aléatoire uniforme)
	// On parcourt le paquet de l'indice nbCartes - 1 jusqu'à l'indice 1 :
	// la carte d'indice i est échangée avec une carte tirée au hasard parmi les indices 0 à i
	Carte temporaire; // sauvegarde d'une carte pendant l'échange
	int j;            // indice tiré au hasard entre 0 et i

	if (!estInitialise(paquet))
		cout << "Erreur melanger : paquet non initialise" << endl;
	else
	{
		// i est un int (et pas un unsigned) pour que la boucle ne fasse rien si nbCartes vaut 0
		for (int i = paquet.nbCartes - 1; i >= 1; i--)
		{
			j = rand() % (i + 1);
			temporaire = paquet.cartes[i];
			paquet.cartes[i] = paquet.cartes[j];
			paquet.cartes[j] = temporaire;
		}
	}
}

//***********************************************************************************************************************************************************************************
// 			Ajout / retrait de cartes
//***********************************************************************************************************************************************************************************
void ajouterDessous(PaquetCartes& paquet, const Carte& carte)
{
	// Vérification des pré-conditions
	// (si une pré-condition n'est pas respectée : message d'erreur et rien n'est modifié)
	if (!estInitialise(paquet))
		cout << "Erreur ajouterDessous : paquet non initialise" << endl;
	else if (estPlein(paquet))
		cout << "Erreur ajouterDessous : le paquet est plein" << endl;
	else
	{
		// La nouvelle carte va dans la première case libre, à l'indice nbCartes
		paquet.cartes[paquet.nbCartes] = carte;
		paquet.nbCartes++;
	}
}

void retirerDessous(PaquetCartes& paquet, Carte& carte)
{
	// Vérification des pré-conditions
	// (si une pré-condition n'est pas respectée : message d'erreur et rien n'est modifié)
	if (!estInitialise(paquet))
		cout << "Erreur retirerDessous : paquet non initialise" << endl;
	else if (estVide(paquet))
		cout << "Erreur retirerDessous : le paquet est vide" << endl;
	else
	{
		// La dernière carte est à l'indice nbCartes - 1
		paquet.nbCartes--;
		carte = paquet.cartes[paquet.nbCartes];
	}
}

void insererCarte(PaquetCartes& paquet, unsigned short int position, numCarte valeur, char enseigne, bool estVisible)
{
	// Vérification des pré-conditions
	// (si une pré-condition n'est pas respectée : message d'erreur et rien n'est modifié)
	if (!estInitialise(paquet))
		cout << "Erreur insererCarte : paquet non initialise" << endl;
	else if (estPlein(paquet))
		cout << "Erreur insererCarte : le paquet est plein" << endl;
	else if (!positionInsertionEstValide(paquet, position))
		cout << "Erreur insererCarte : position invalide" << endl;
	else
	{
		// Décalage d'un rang vers la droite des cartes situées à partir de "position".
		// On part de la fin du paquet pour ne pas écraser de carte avant de l'avoir déplacée.
		// i est une position : la carte en position i (indice i - 1) va à l'indice i
		for (unsigned short int i = paquet.nbCartes; i >= position; i--)
		{
			paquet.cartes[i] = paquet.cartes[i - 1];
		}

		// La place (indice position - 1) est libre : on y range la nouvelle carte
		paquet.cartes[position - 1].numero = valeur;
		paquet.cartes[position - 1].symbole = enseigne;
		paquet.cartes[position - 1].visible = estVisible;
		paquet.nbCartes++;
	}
}

void ajouterDessus(PaquetCartes& paquet, numCarte valeur, char enseigne, bool estVisible)
{
	// Vérification des pré-conditions
	// (si une pré-condition n'est pas respectée : message d'erreur et rien n'est modifié)
	if (!estInitialise(paquet))
		cout << "Erreur ajouterDessus : paquet non initialise" << endl;
	else if (estPlein(paquet))
		cout << "Erreur ajouterDessus : le paquet est plein" << endl;
	else
	{
		insererCarte(paquet, 1, valeur, enseigne, estVisible);
	}
}

void retirerCarte(PaquetCartes& paquet, unsigned short int position, numCarte& valeur, char& enseigne, bool& estVisible)
{
	// Vérification des pré-conditions
	// (si une pré-condition n'est pas respectée : message d'erreur et rien n'est modifié)
	if (!estInitialise(paquet))
		cout << "Erreur retirerCarte : paquet non initialise" << endl;
	else if (!positionEstValide(paquet, position))
		cout << "Erreur retirerCarte : position invalide" << endl;
	else
	{
		// Sauvegarde de la carte retirée
		valeur = paquet.cartes[position - 1].numero;
		enseigne = paquet.cartes[position - 1].symbole;
		estVisible = paquet.cartes[position - 1].visible;

		// Décalage d'un rang vers la gauche des cartes situées après "position"
		// On part de la carte retirée vers la fin du paquet
		for (unsigned short int i = position; i < paquet.nbCartes; i++)
		{
			paquet.cartes[i - 1] = paquet.cartes[i];
		}
		paquet.nbCartes--;
	}
}

void piocherDessus(PaquetCartes& paquet, numCarte& valeur, char& enseigne, bool& estVisible)
{
	// Vérification des pré-conditions
	// (si une pré-condition n'est pas respectée : message d'erreur et rien n'est modifié)
	if (!estInitialise(paquet))
		cout << "Erreur piocherDessus : paquet non initialise" << endl;
	else if (estVide(paquet))
		cout << "Erreur piocherDessus : le paquet est vide" << endl;
	else
	{
		retirerCarte(paquet, 1, valeur, enseigne, estVisible);
	}
}

//***********************************************************************************************************************************************************************************
// 			Observateurs de recherche, d'ordre et de séries
//***********************************************************************************************************************************************************************************
unsigned short int rechercherCarte(const PaquetCartes& paquet, numCarte numRechercher, char symboleRechercher)
{
	// Modèle algorithmique : recherche de la 1re occurrence d'un élément satisfaisant une propriété
	// Propriété : la carte a le numéro ET le symbole recherchés
	// Arrêt : carte trouvée OU toutes les cartes examinées

	// 1. Initialiser la recherche
	unsigned short int i = 0;        // indice de la carte examinée
	bool trouve = false;             // vrai dès que la carte est trouvée
	unsigned short int position = 0; // résultat : position de la carte, 0 si absente

	// Vérification des pré-conditions (si le paquet n'est pas initialisé : message d'erreur et le résultat vaut 0)
	if (!estInitialise(paquet))
		cout << "Erreur rechercherCarte : paquet non initialise" << endl;
	else
	{
		// 2. Faire la recherche
		while (!trouve && i < paquet.nbCartes)
		{
			if (paquet.cartes[i].numero == numRechercher && paquet.cartes[i].symbole == symboleRechercher)
				trouve = true;
			else
				i++;
		}
		if (trouve)
			position = i + 1; // l'indice i correspond à la position i + 1
	}

	// 3. Retourner le résultat
	return position;
}

bool contientNumero(const PaquetCartes& paquet, numCarte numRechercher)
{
	// Modèle algorithmique : recherche de la 1re occurrence d'un élément satisfaisant une propriété
	// Propriété : la carte a le numéro recherché
	// Arrêt : carte trouvée OU toutes les cartes examinées

	// 1. Initialiser la recherche
	unsigned short int i = 0;  // indice de la carte examinée
	bool trouve = false;       // vrai dès qu'une carte a le bon numéro

	// Vérification des pré-conditions (si le paquet n'est pas initialisé : message d'erreur et le résultat reste faux)
	if (!estInitialise(paquet))
		cout << "Erreur contientNumero : paquet non initialise" << endl;
	else
	{
		// 2. Faire la recherche
		while (!trouve && i < paquet.nbCartes)
		{
			if (paquet.cartes[i].numero == numRechercher)
				trouve = true;
			else
				i++;
		}
	}

	// 3. Retourner le résultat
	return trouve;
}

bool estTrie(const PaquetCartes& paquet)
{
	// Modèle algorithmique : recherche du premier contre-exemple faisant échouer la propriété
	// Propriété : chaque carte a un numéro >= à celui de la carte précédente
	// Contre-exemple : une carte dont le numéro est < à celui de la carte précédente
	// Arrêt : contre-exemple trouvé OU toutes les paires de cartes voisines examinées

	// 1. Initialiser la recherche
	unsigned short int i = 1;  // indice de la carte comparée à la précédente (indice i - 1)
	bool trie = true;          // devient faux dès qu'un contre-exemple est trouvé

	// Vérification des pré-conditions (si le paquet n'est pas initialisé : message d'erreur et le résultat est faux)
	if (!estInitialise(paquet))
	{
		cout << "Erreur estTrie : paquet non initialise" << endl;
		trie = false;
	}
	else
	{
		// 2. Faire la recherche (un paquet de 0 ou 1 carte n'entre pas dans la boucle : il est trié)
		while (trie && i < paquet.nbCartes)
		{
			if (paquet.cartes[i].numero < paquet.cartes[i - 1].numero)
				trie = false;
			else
				i++;
		}
	}

	// 3. Retourner le résultat
	return trie;
}

bool existeSuite(const PaquetCartes& paquet, unsigned short int longueur)
{
	// Modèle algorithmique : recherche d'une suite de "longueur" cartes consécutives satisfaisant une propriété,
	//                        avec arrêt anticipé dès qu'il ne reste plus assez de cartes
	// Propriété : la carte a le même symbole que la précédente et son numéro vaut celui de la précédente + 1
	// Arrêt : suite trouvée OU plus assez de cartes restantes pour compléter la suite en cours

	// 1. Initialiser la recherche
	bool trouve = false;                     // vrai dès qu'une suite assez longue est trouvée
	unsigned short int longueurCourante = 1; // longueur de la suite qui se termine à la carte précédente
	unsigned short int i = 1;                // indice de la carte examinée

	// Vérification des pré-conditions (si l'une n'est pas respectée : message d'erreur et le résultat reste faux)
	if (!estInitialise(paquet))
		cout << "Erreur existeSuite : paquet non initialise" << endl;
	else if (longueur < 2)
		cout << "Erreur existeSuite : la longueur doit etre >= 2" << endl;
	else if (longueur <= paquet.nbCartes) // si longueur > nbCartes, le résultat reste faux
	{
		// 2. Faire la recherche
		// Il reste nbCartes - i cartes à examiner et il en manque longueur - longueurCourante
		while (!trouve && longueur - longueurCourante <= paquet.nbCartes - i)
		{
			if (paquet.cartes[i].symbole == paquet.cartes[i - 1].symbole
				&& paquet.cartes[i].numero == paquet.cartes[i - 1].numero + 1)
				longueurCourante++;   // la suite continue
			else
				longueurCourante = 1; // une nouvelle suite commence à cette carte

			if (longueurCourante == longueur)
				trouve = true;
			i++;
		}
	}

	// 3. Retourner le résultat
	return trouve;
}

bool contientCarte(const PaquetCartes& paquet, numCarte valeur, char enseigne)
{
	// Modèle algorithmique : recherche de la 1re occurrence d'un élément satisfaisant une propriété
	// Propriété : la carte a la valeur ET l'enseigne recherchées
	// Arrêt : carte trouvée OU toutes les cartes examinées

	// 1. Initialiser la recherche
	unsigned short int i = 0;  // indice de la carte examinée
	bool trouve = false;       // vrai dès que la carte est trouvée

	// Vérification des pré-conditions (si le paquet n'est pas initialisé : message d'erreur et le résultat reste faux)
	if (!estInitialise(paquet))
		cout << "Erreur contientCarte : paquet non initialise" << endl;
	else
	{
		// 2. Faire la recherche
		while (!trouve && i < paquet.nbCartes)
		{
			if (paquet.cartes[i].numero == valeur && paquet.cartes[i].symbole == enseigne)
				trouve = true;
			else
				i++;
		}
	}

	// 3. Retourner le résultat
	return trouve;
}

bool contientValeur(const PaquetCartes& paquet, numCarte valeur)
{
	// Modèle algorithmique : recherche de la 1re occurrence d'un élément satisfaisant une propriété
	// Propriété : la carte a la valeur recherchée
	// Arrêt : carte trouvée OU toutes les cartes examinées

	// 1. Initialiser la recherche
	unsigned short int i = 0;  // indice de la carte examinée
	bool trouve = false;       // vrai dès qu'une carte a la bonne valeur

	// Vérification des pré-conditions (si le paquet n'est pas initialisé : message d'erreur et le résultat reste faux)
	if (!estInitialise(paquet))
		cout << "Erreur contientValeur : paquet non initialise" << endl;
	else
	{
		// 2. Faire la recherche
		while (!trouve && i < paquet.nbCartes)
		{
			if (paquet.cartes[i].numero == valeur)
				trouve = true;
			else
				i++;
		}
	}

	// 3. Retourner le résultat
	return trouve;
}

bool contientEnseigne(const PaquetCartes& paquet, char enseigne)
{
	// Modèle algorithmique : recherche de la 1re occurrence d'un élément satisfaisant une propriété
	// Propriété : la carte a l'enseigne recherchée
	// Arrêt : carte trouvée OU toutes les cartes examinées

	// 1. Initialiser la recherche
	unsigned short int i = 0;  // indice de la carte examinée
	bool trouve = false;       // vrai dès qu'une carte a la bonne enseigne

	// Vérification des pré-conditions (si le paquet n'est pas initialisé : message d'erreur et le résultat reste faux)
	if (!estInitialise(paquet))
		cout << "Erreur contientEnseigne : paquet non initialise" << endl;
	else
	{
		// 2. Faire la recherche
		while (!trouve && i < paquet.nbCartes)
		{
			if (paquet.cartes[i].symbole == enseigne)
				trouve = true;
			else
				i++;
		}
	}

	// 3. Retourner le résultat
	return trouve;
}

bool toutesMemeEnseigne(const PaquetCartes& paquet)
{
	// Modèle algorithmique : recherche du premier contre-exemple faisant échouer la propriété
	// Propriété : chaque carte a la même enseigne que la première carte
	// Contre-exemple : une carte dont l'enseigne est différente de celle de la première carte
	// Arrêt : contre-exemple trouvé OU toutes les cartes examinées

	// 1. Initialiser la recherche
	unsigned short int i = 1;  // indice de la carte comparée à la première (indice 0)
	bool memeEnseigne = true;  // devient faux dès qu'un contre-exemple est trouvé

	// Vérification des pré-conditions (si le paquet n'est pas initialisé : message d'erreur et le résultat est faux)
	if (!estInitialise(paquet))
	{
		cout << "Erreur toutesMemeEnseigne : paquet non initialise" << endl;
		memeEnseigne = false;
	}
	else
	{
		// 2. Faire la recherche (un paquet de 0 ou 1 carte n'entre pas dans la boucle : résultat vrai)
		while (memeEnseigne && i < paquet.nbCartes)
		{
			if (paquet.cartes[i].symbole != paquet.cartes[0].symbole)
				memeEnseigne = false;
			else
				i++;
		}
	}

	// 3. Retourner le résultat
	return memeEnseigne;
}

bool estTrieParValeurCroissante(const PaquetCartes& paquet)
{
	// Modèle algorithmique : recherche du premier contre-exemple faisant échouer la propriété
	// Propriété : chaque carte a une valeur >= à celle de la carte précédente
	// Contre-exemple : une carte dont la valeur est < à celle de la carte précédente
	// Arrêt : contre-exemple trouvé OU toutes les paires de cartes voisines examinées

	// 1. Initialiser la recherche
	unsigned short int i = 1;  // indice de la carte comparée à la précédente (indice i - 1)
	bool trie = true;          // devient faux dès qu'un contre-exemple est trouvé

	// Vérification des pré-conditions (si le paquet n'est pas initialisé : message d'erreur et le résultat est faux)
	if (!estInitialise(paquet))
	{
		cout << "Erreur estTrieParValeurCroissante : paquet non initialise" << endl;
		trie = false;
	}
	else
	{
		// 2. Faire la recherche (un paquet de 0 ou 1 carte n'entre pas dans la boucle : il est trié)
		while (trie && i < paquet.nbCartes)
		{
			if (paquet.cartes[i].numero < paquet.cartes[i - 1].numero)
				trie = false;
			else
				i++;
		}
	}

	// 3. Retourner le résultat
	return trie;
}

bool compteNCartesConsecutivesMemeEnseigne(const PaquetCartes& paquet, unsigned short int nbSeuil)
{
	// Modèle algorithmique : recherche d'une suite de nbSeuil cartes consécutives satisfaisant une propriété,
	//                        avec arrêt anticipé dès qu'il ne reste plus assez de cartes
	// Propriété : la carte a la même enseigne que la carte précédente
	// Arrêt : suite trouvée OU plus assez de cartes restantes pour atteindre nbSeuil

	// 1. Initialiser la recherche
	bool trouve = false;                   // vrai dès que nbSeuil cartes consécutives ont la même enseigne
	unsigned short int nbConsecutives = 1; // nombre de cartes de la suite qui se termine à la carte précédente
	unsigned short int i = 1;              // indice de la carte examinée

	// Vérification des pré-conditions (si l'une n'est pas respectée : message d'erreur et le résultat reste faux)
	if (!estInitialise(paquet))
		cout << "Erreur compteNCartesConsecutivesMemeEnseigne : paquet non initialise" << endl;
	else if (nbSeuil < 1)
		cout << "Erreur compteNCartesConsecutivesMemeEnseigne : nbSeuil doit etre >= 1" << endl;
	else if (nbSeuil <= paquet.nbCartes) // si nbSeuil > nbCartes, le résultat reste faux
	{
		// 2. Faire la recherche
		// Cas nbSeuil = 1 : la première carte suffit
		if (nbConsecutives == nbSeuil)
			trouve = true;

		// Il reste nbCartes - i cartes à examiner et il en manque nbSeuil - nbConsecutives
		while (!trouve && nbSeuil - nbConsecutives <= paquet.nbCartes - i)
		{
			if (paquet.cartes[i].symbole == paquet.cartes[i - 1].symbole)
				nbConsecutives++;   // la suite continue
			else
				nbConsecutives = 1; // une nouvelle suite commence à cette carte

			if (nbConsecutives == nbSeuil)
				trouve = true;
			i++;
		}
	}

	// 3. Retourner le résultat
	return trouve;
}

bool compteNCartesConsecutivesMemeValeur(const PaquetCartes& paquet, unsigned short int nbSeuil)
{
	// Modèle algorithmique : recherche d'une suite de nbSeuil cartes consécutives satisfaisant une propriété,
	//                        avec arrêt anticipé dès qu'il ne reste plus assez de cartes
	// Propriété : la carte a la même valeur que la carte précédente
	// Arrêt : suite trouvée OU plus assez de cartes restantes pour atteindre nbSeuil

	// 1. Initialiser la recherche
	bool trouve = false;                   // vrai dès que nbSeuil cartes consécutives ont la même valeur
	unsigned short int nbConsecutives = 1; // nombre de cartes de la suite qui se termine à la carte précédente
	unsigned short int i = 1;              // indice de la carte examinée

	// Vérification des pré-conditions (si l'une n'est pas respectée : message d'erreur et le résultat reste faux)
	if (!estInitialise(paquet))
		cout << "Erreur compteNCartesConsecutivesMemeValeur : paquet non initialise" << endl;
	else if (nbSeuil < 1)
		cout << "Erreur compteNCartesConsecutivesMemeValeur : nbSeuil doit etre >= 1" << endl;
	else if (nbSeuil <= paquet.nbCartes) // si nbSeuil > nbCartes, le résultat reste faux
	{
		// 2. Faire la recherche
		// Cas nbSeuil = 1 : la première carte suffit
		if (nbConsecutives == nbSeuil)
			trouve = true;

		// Il reste nbCartes - i cartes à examiner et il en manque nbSeuil - nbConsecutives
		while (!trouve && nbSeuil - nbConsecutives <= paquet.nbCartes - i)
		{
			if (paquet.cartes[i].numero == paquet.cartes[i - 1].numero)
				nbConsecutives++;   // la suite continue
			else
				nbConsecutives = 1; // une nouvelle suite commence à cette carte

			if (nbConsecutives == nbSeuil)
				trouve = true;
			i++;
		}
	}

	// 3. Retourner le résultat
	return trouve;
}

//***********************************************************************************************************************************************************************************
// 			Entrées - Sorties
//***********************************************************************************************************************************************************************************
void afficher(const PaquetCartes& paquet)
{
	if (!estInitialise(paquet))
		cout << "Erreur afficher : paquet non initialise" << endl;
	else if (estVide(paquet))
		cout << "paquet vide" << endl;
	else
	{
		// Parcours complet des positions 1 à nbCartes (indices 0 à nbCartes - 1)
		for (unsigned short int i = 0; i < paquet.nbCartes; i++)
		{
			cout << i + 1 << ":";
			if (estCarteVisible(paquet.cartes[i]))
			{
				// Valeur : As, V (valet), D (dame), R (roi), sinon le nombre
				if (paquet.cartes[i].numero == as)
					cout << "As";
				else if (paquet.cartes[i].numero == valet)
					cout << "V";
				else if (paquet.cartes[i].numero == dame)
					cout << "D";
				else if (paquet.cartes[i].numero == roi)
					cout << "R";
				else
					cout << paquet.cartes[i].numero;
				cout << paquet.cartes[i].symbole;
			}
			else
			{
				cout << paquet.symboleDos;
			}
			cout << " ";
		}
		cout << endl;
	}
}
