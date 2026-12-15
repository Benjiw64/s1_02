/*
Auteur(s) :   Mathis DUNOGUE, Paul CHEVALIER , Gregoire PINEAU, Benjamin CAPITON, Oihan Aizpurua
Nom du Projet :   Projet C++ → Jeu de cartes
Date : 07/12/2026 vers 15h30
Remarque(s) :   Fichier d'entête du paquet de cartes 
*/


#ifndef PAQUET_CARTES_H
#define PAQUET_CARTES_H

#include <iostream>
using namespace std;

enum numCarte {as=1, deux, trois, quatre, cinq, six, sept, huit, neuf, dix , valet, dame, roi};
struct Carte
{
	numCarte numero; //Numéro de la carte, de 2 à 10 et valet, dame, roi et as 
	char symbole; //Symbole de la carte ( C : cœur ♥, K : carreau♦, T : trèfle♣, P : pique♠ )
	bool visible; //Faux si la carte est face cachée, vrai sinon
};

const unsigned short int MAX_CARTES = 104; //Taille physique du tableau cartes
struct PaquetCartes
{
	Carte cartes[MAX_CARTES]; //Tableau des cartes Carte contenues dans le paquet
	unsigned int capaciteMax; //Capacité maximale de cartes disponibles en fonction du jeu
	unsigned short int nbCartes; //Nombre courant de cartes dans le paquet
	char symboleDos; //Le caractère de dos affiché lorsque la carte est face cachée
};

// Convention : les positions vont de 1 (dessus du paquet) à nbCartes (dessous).
// La carte en position p est stockée à l'indice p - 1 dans cartes[].

//***********************************************************************************************************************************************************************************
// 			Famille 1 - Initialisateurs
//***********************************************************************************************************************************************************************************
void initialiser (PaquetCartes& paquet, unsigned int capaciteMax);
/*
 * But : Initialiser un paquet de cartes vide
 *
 * Paramètres :
 *   - paquet          : le paquet à initialiser
 *   - capaciteMax     : le nombre maximal de cartes du paquet selon le jeu (32, 52, 104...)
 * Pré-conditions :
 *   - 1 <= capaciteMax <= MAX_CARTES
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Paquet vide (nbCartes = 0) avec la capacité maximale renseignée
 */

void ajouterFamille (PaquetCartes& paquet, char symbole);
/*
 * But : Ajouter dessous les 13 cartes (as à roi) d'un même symbole, face cachée
 *
 * Paramètres :
 *   - paquet          : le paquet auquel on ajoute la famille
 *   - symbole         : le symbole de la famille ('C', 'K', 'P' ou 'T')
 * Pré-conditions :
 *   - symbole vaut 'C', 'K', 'P' ou 'T'
 *   - nbCartes + 13 <= capaciteMax
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Le paquet contient 13 cartes de plus (nbCartes augmente de 13)
 */

//***********************************************************************************************************************************************************************************
// 			Famille 2 - Getters et validité
//***********************************************************************************************************************************************************************************
unsigned int getCapaciteMax(const PaquetCartes& paquet);
/*
 * But :  Obtenir la capacité max du paquet selon le jeu
 *
 * Paramètres :
 *   - paquet          : le paquet dont on utilise le nombre maximal de cartes
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - capacité maximale du paquet
 */
 
unsigned short int getNbCartes(const PaquetCartes& paquet);
/*
 * But :  Obtenir le nombre actuel de cartes dans le paquet
 *
 * Paramètres :
 *   - paquet          : le paquet dont on utilise le nombre courant de cartes
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - nombre courant de cartes dans le paquet
 */
char getSymboleDos(const PaquetCartes& paquet);
/*
 * But :  Obtenir le caractère affiché pour une carte face cachée
 *
 * Paramètres :
 *   - paquet          : le paquet dont on lit le symbole de dos
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Le caractère de dos des cartes
 */
bool positionEstValide(const PaquetCartes& paquet, unsigned short int position);
/*
 * But :  Savoir si une position désigne une carte du paquet
 *
 * Paramètres :
 *   - paquet          : le paquet testé
 *   - position        : la position à tester
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si 1 <= position <= nbCartes, faux sinon
 */
bool positionInsertionEstValide(const PaquetCartes& paquet, unsigned short int position);
/*
 * But :  Savoir si on peut insérer une carte à cette position
 *
 * Paramètres :
 *   - paquet          : le paquet testé
 *   - position        : la position d'insertion à tester
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si 1 <= position <= nbCartes + 1 (dessous compris), faux sinon
 */
//***********************************************************************************************************************************************************************************
// 			Famille 3 - Getters et setters des cartes
//***********************************************************************************************************************************************************************************
numCarte getValeurCarte(const Carte& carte);
/*
 * But :  Renvoyer la valeur (numéro) de la carte
 *
 * Paramètres :
 *   - carte		: carte dont on récupère la valeur
 * Pré-conditions :
 *   - La carte existe
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - La valeur de la carte, de as (1) à roi (13)
 */
char getEnseigneCarte(const Carte& carte);
/*
 * But :  Renvoie le symbole de la carte
 *
 * Paramètres : 
 *   - carte		: carte dont on récupère le symbole
 * Pré-conditions :
 *   - La carte existe
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Le symbole de la carte
 */
bool estCarteVisible(const Carte& carte);
/*
 * But :  Déterminer si la carte est visible
 *
 * Paramètres :
 *   - carte		: carte dont on teste la visibilité
 * Pré-conditions :
 *   - La carte existe
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si la carte est face visible, faux si elle est cachée
 */

void setVisibiliteCarte(Carte& carte, bool estVisible);
/*
 * But :  Rendre une carte visible ou cachée
 *
 * Paramètres :
 *   - carte		: la carte à modifier
 *   - estVisible	: vrai pour la montrer, faux pour la cacher
 * Pré-conditions :
 *   - La carte existe
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - La carte a la visibilité demandée, valeur et symbole inchangés
 */
//***********************************************************************************************************************************************************************************
// 			Famille 4 - Observateurs globaux & comptages
//***********************************************************************************************************************************************************************************
bool estVide(const PaquetCartes& paquet);
/*
 * But :  Savoir si le paquet ne contient aucune carte
 *
 * Paramètres :
 *   - paquet          : le paquet testé
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si nbCartes == 0, faux sinon
 */
bool estPlein(const PaquetCartes& paquet);
/*
 * But :  Savoir si on ne peut plus ajouter de carte au paquet
 *
 * Paramètres :
 *   - paquet          : le paquet testé
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si nbCartes == capaciteMax, faux sinon
 */
unsigned int compterCartesEnseigne(const PaquetCartes& paquet, char symbole);
/*
 * But :  Compter les cartes du paquet ayant un symbole donné
 *
 * Paramètres :
 *   - paquet          : le paquet parcouru
 *   - symbole         : le symbole recherché ('C', 'K', 'P' ou 'T')
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Nombre de cartes de ce symbole, entre 0 et nbCartes
 */
unsigned int compterCartesValeur(const PaquetCartes& paquet, numCarte valeur);
/*
 * But :  Compter les cartes du paquet ayant une valeur donnée
 *
 * Paramètres :
 *   - paquet          : le paquet parcouru
 *   - valeur          : la valeur recherchée (as à roi)
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Nombre de cartes de cette valeur, entre 0 et nbCartes
 */
unsigned int sommeValeurs(const PaquetCartes& paquet);
/*
 * But :  Calculer la somme des valeurs des cartes du paquet (as = 1, valet = 11, dame = 12, roi = 13)
 *
 * Paramètres :
 *   - paquet          : le paquet parcouru
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - La somme des valeurs (0 si le paquet est vide)
 */
//***********************************************************************************************************************************************************************************
// 			Famille 5 - Modificateurs 
//***********************************************************************************************************************************************************************************
void vider(PaquetCartes& paquet);
/*
 * But :  Retirer toutes les cartes du paquet
 *
 * Paramètres :
 *   - paquet          : le paquet à vider
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Paquet avec nbCartes = 0, capaciteMax et symboleDos conservés
 */
void visibiliserTout(PaquetCartes& paquet);
/*
 * But :  Mettre toutes les cartes du paquet face visible
 *
 * Paramètres :
 *   - paquet          : le paquet à modifier
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Toutes les cartes ont visible = vrai, ordre et nbCartes inchangés
 */
void cacherTout(PaquetCartes& paquet);
/*
 * But :  Mettre toutes les cartes du paquet face cachée
 *
 * Paramètres :
 *   - paquet          : le paquet à modifier
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Toutes les cartes ont visible = faux, ordre et nbCartes inchangés
 */
void echangerCartes(PaquetCartes& paquet, unsigned short int pos1, unsigned short int pos2);
/*
 * But :  Échanger deux cartes du paquet (utile pour mélanger ou trier)
 *
 * Paramètres :
 *   - paquet          : le paquet à modifier
 *   - pos1, pos2      : les positions des deux cartes à échanger
 * Pré-conditions :
 *   - pos1 et pos2 sont des positions valides
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Les cartes en pos1 et pos2 sont permutées, les autres inchangées
 */

//***********************************************************************************************************************************************************************************
// 			Famille 6 - Ajout / retrait en fin de paquet, sans décalage
//***********************************************************************************************************************************************************************************
void ajouterDessous(PaquetCartes& paquet, const Carte& carte);
/*
 * But :  Ajouter une carte sous le paquet
 *
 * Paramètres :
 *   - paquet          : le paquet auquel on ajoute la carte
 *   - carte           : la carte à ajouter
 * Pré-conditions :
 *   - Le paquet n'est pas plein (nbCartes < capaciteMax)
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - La carte est en position nbCartes (nouvelle valeur), nbCartes augmente de 1
 */
void retirerDessous(PaquetCartes& paquet, Carte& carte);
/*
 * But :  Retirer la carte du dessous du paquet et la récupérer
 *
 * Paramètres :
 *   - paquet          : le paquet dont on retire la carte
 *   - carte           : (sortie) reçoit la carte retirée
 * Pré-conditions :
 *   - Le paquet n'est pas vide (nbCartes > 0)
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - carte contient l'ancienne dernière carte, nbCartes diminue de 1
 */
//***********************************************************************************************************************************************************************************
// 			Famille 7 - Observateurs de recherche, d'ordre et de séries
//***********************************************************************************************************************************************************************************
unsigned short int rechercherCarte(const PaquetCartes& paquet, numCarte numRechercher, char symboleRechercher);
/*
 * But :  retourne la position de la première carte ayant un numéro et un symbole donnés. Retourne 0 si elle est absente.
 *
 * Paramètres :
 *   - paquet          : le paquet à afficher
 * Pré-conditions :
 * Résultat :  entier dans [0, nbCartes]
 * post-conditions : 
 * le paquet est inchangé.
 * Illustration : rechercherCarte(P1, 7, 'T') → 3 ; rechercherCarte(P1, 7, 'C') → 0.
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Affichage à l'écran, le paquet est inchangé
 */
//***********************************************************************************************************************************************************************************
// 			Famille 8 - Entrées - Sorties
//***********************************************************************************************************************************************************************************
void afficher(const PaquetCartes& paquet);
/*
 * But :  Afficher le paquet selon la vue externe : de la position 1 à nbCartes,
 *        valeur et symbole si la carte est visible, symboleDos sinon
 *
 * Paramètres :
 *   - paquet          : le paquet à afficher
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Affichage à l'écran, le paquet est inchangé
 */

#endif