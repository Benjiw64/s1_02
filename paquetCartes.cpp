/*
Auteur(s) :   Mathis DUNOGUE, Paul CHEVALIER , Gregoire PINEAU, Benjamin CAPITON, Oihan Aizpurua
Nom du Projet :   Projet C++ → Jeu de cartes
Date : 13/12/2026
Remarque(s) :   Fichier d'implémentation du paquet de cartes
*/

#include "paquetCartes.h"
#include <iostream>
using namespace std;

//***********************************************************************************************************************************************************************************
// 			Getters et validité
//***********************************************************************************************************************************************************************************
unsigned int getCapaciteMax(const PaquetCartes& paquet)
{
	return paquet.capaciteMax;
}

unsigned short int getNbCartes(const PaquetCartes& paquet)
{
	return paquet.nbCartes;
}

char getSymboleDos(const PaquetCartes& paquet)
{
	return paquet.symboleDos;
}

bool positionEstValide(const PaquetCartes& paquet, unsigned short int position)
{
	return position >= 1 && position <= paquet.nbCartes;
}

bool positionInsertionEstValide(const PaquetCartes& paquet, unsigned short int position)
{
	// On peut insérer de la position 1 jusqu'à nbCartes + 1 (sous le paquet)
	return position >= 1 && position <= paquet.nbCartes + 1;
}

//***********************************************************************************************************************************************************************************
// 			Getters et setters des cartes
//***********************************************************************************************************************************************************************************
numCarte getValeurCarte(const Carte& carte)
{
	return carte.numero;
}

char getEnseigneCarte(const Carte& carte)
{
	return carte.symbole;
}

bool estCarteVisible(const Carte& carte)
{
	return carte.visible;
}

void setVisibiliteCarte(Carte& carte, bool estVisible)
{
	carte.visible = estVisible;
}

//***********************************************************************************************************************************************************************************
// 			Observateurs globaux & comptages
//***********************************************************************************************************************************************************************************
bool estVide(const PaquetCartes& paquet)
{
	return paquet.nbCartes == 0;
}

bool estPlein(const PaquetCartes& paquet)
{
	// Le test se fait avec capaciteMax et non MAX_CARTES (ex : paquet de 32 cartes)
	return paquet.nbCartes == paquet.capaciteMax;
}

unsigned int compterCartesEnseigne(const PaquetCartes& paquet, char symbole)
{
	unsigned int compteur = 0;
	// Les cartes utiles sont de cartes[0] à cartes[nbCartes - 1]
	for (unsigned short int i = 0; i < paquet.nbCartes; i++)
	{
		if (paquet.cartes[i].symbole == symbole)
			compteur++;
	}
	return compteur;
}

unsigned int compterCartesValeur(const PaquetCartes& paquet, numCarte valeur)
{
	unsigned int compteur = 0;
	for (unsigned short int i = 0; i < paquet.nbCartes; i++)
	{
		if (paquet.cartes[i].numero == valeur)
			compteur++;
	}
	return compteur;
}

unsigned int sommeValeurs(const PaquetCartes& paquet)
{
	unsigned int somme = 0;
	for (unsigned short int i = 0; i < paquet.nbCartes; i++)
	{
		somme += static_cast<unsigned int>(paquet.cartes[i].numero); // as = 1 ... roi = 13
	}
	return somme;
}
