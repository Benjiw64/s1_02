/*
Auteur(s) :   Mathis DUNOGUE, Paul CHEVALIER , Gregoire PINEAU, Benjamin CAPITON, Oihan Aizpurua
Nom du Projet :   Projet C++ → Jeu de cartes
Date : 15/12/2026
Remarque(s) :   Programme de test du TAD PaquetCartes
*/

#include "paquetCartes.h"
#include <iostream>
#include <cstdlib> // pour srand et rand
#include <ctime>   // pour time
#include <string>
using namespace std;

// Affiche "OK" ou "ERREUR" suivi du nom du test
void verifier(bool resultat, string nomTest)
{
	if (resultat)
		cout << "OK      : " << nomTest << endl;
	else
		cout << "ERREUR  : " << nomTest << endl;
}

int main()
{
	PaquetCartes paquet;     // paquet utilisé pour les tests
	numCarte valeur;         // valeur d'une carte retirée
	char enseigne;           // enseigne d'une carte retirée
	bool estVisible;         // visibilité d'une carte retirée

	srand(time(0)); // à faire une seule fois, pour que melanger donne un ordre différent à chaque exécution

	// ----- Famille 1 : initialisateurs -----
	cout << "--- Initialisation ---" << endl;
	initialiser(paquet, 52);
	verifier(estVide(paquet) && getCapaciteMax(paquet) == 52, "initialiser donne un paquet vide de capacite 52");
	ajouterFamille(paquet, 'C');
	ajouterFamille(paquet, 'K');
	ajouterFamille(paquet, 'P');
	ajouterFamille(paquet, 'T');
	verifier(getNbCartes(paquet) == 52 && estPlein(paquet), "4 familles = 52 cartes, paquet plein");
	verifier(compterCartesEnseigne(paquet, 'K') == 13 && compterCartesValeur(paquet, as) == 4, "13 carreaux et 4 as");

	// ----- Famille 7 : recherches sur le paquet ordonné -----
	cout << "--- Recherches ---" << endl;
	verifier(rechercherCarte(paquet, as, 'C') == 1, "rechercherCarte(as, C) = 1");
	verifier(rechercherCarte(paquet, roi, 'T') == 52, "rechercherCarte(roi, T) = 52");
	verifier(contientCarte(paquet, dame, 'P') && contientValeur(paquet, sept) && contientNumero(paquet, dix), "contientCarte / contientValeur / contientNumero");
	verifier(contientEnseigne(paquet, 'T') && !toutesMemeEnseigne(paquet), "contientEnseigne et toutesMemeEnseigne");
	verifier(!estTrie(paquet) && !estTrieParValeurCroissante(paquet), "le paquet complet n'est pas trie par valeur");
	verifier(existeSuite(paquet, 13) && !existeSuite(paquet, 14), "existe une suite de 13 mais pas de 14");
	verifier(compteNCartesConsecutivesMemeEnseigne(paquet, 13) && !compteNCartesConsecutivesMemeEnseigne(paquet, 14), "13 cartes consecutives de meme enseigne");
	verifier(!compteNCartesConsecutivesMemeValeur(paquet, 2), "pas 2 cartes consecutives de meme valeur");

	// ----- Famille 6 : insertion et retrait avec décalage -----
	cout << "--- Insertion et retrait ---" << endl;
	initialiser(paquet, 10);
	ajouterDessous(paquet, {as, 'P', true});
	ajouterDessous(paquet, {dame, 'C', false});
	ajouterDessous(paquet, {sept, 'T', true});
	afficher(paquet); // attendu : 1:AsP 2:# 3:7T
	insererCarte(paquet, 2, cinq, 'K', true);
	afficher(paquet); // attendu : 1:AsP 2:5K 3:# 4:7T
	verifier(rechercherCarte(paquet, cinq, 'K') == 2 && rechercherCarte(paquet, dame, 'C') == 3, "insererCarte en position 2");
	ajouterDessus(paquet, roi, 'C', true);
	verifier(rechercherCarte(paquet, roi, 'C') == 1 && getNbCartes(paquet) == 5, "ajouterDessus");
	retirerCarte(paquet, 4, valeur, enseigne, estVisible);
	verifier(valeur == dame && enseigne == 'C' && !estVisible && getNbCartes(paquet) == 4, "retirerCarte en position 4");
	piocherDessus(paquet, valeur, enseigne, estVisible);
	verifier(valeur == roi && enseigne == 'C' && getNbCartes(paquet) == 3, "piocherDessus");
	afficher(paquet); // attendu : 1:AsP 2:5K 3:7T
	verifier(estTrie(paquet) && estTrieParValeurCroissante(paquet), "as, 5, 7 est trie");
	insererCarte(paquet, 9, deux, 'P', true);
	verifier(getNbCartes(paquet) == 3, "insererCarte a une position invalide ne fait rien");

	// ----- Famille 5 : mélange -----
	cout << "--- Melange ---" << endl;
	initialiser(paquet, 52);
	ajouterFamille(paquet, 'C');
	ajouterFamille(paquet, 'P');
	visibiliserTout(paquet);
	melanger(paquet);
	afficher(paquet);
	verifier(getNbCartes(paquet) == 26 && contientCarte(paquet, roi, 'P') && contientCarte(paquet, as, 'C'), "melanger garde toutes les cartes");

	vider(paquet);
	verifier(estVide(paquet), "vider");
	afficher(paquet); // attendu : paquet vide

	// ----- Pré-conditions non respectées : un message d'erreur doit s'afficher -----
	cout << "--- Erreurs (4 messages attendus) ---" << endl;
	piocherDessus(paquet, valeur, enseigne, estVisible);  // paquet vide
	retirerCarte(paquet, 1, valeur, enseigne, estVisible); // position invalide
	ajouterFamille(paquet, 'X');                           // symbole inconnu
	initialiser(paquet, 2);
	ajouterDessus(paquet, as, 'C', true);
	ajouterDessus(paquet, deux, 'C', true);
	ajouterDessus(paquet, trois, 'C', true);               // paquet plein
	verifier(getNbCartes(paquet) == 2, "rien n'est modifie apres une erreur");

	return 0;
}
