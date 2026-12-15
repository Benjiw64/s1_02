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
 *   - Si la pré-condition n'est pas respectée : un message d'erreur est affiché et capaciteMax est ramenée à MAX_CARTES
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
 *   - Le paquet a été initialisé
 *   - symbole vaut 'C', 'K', 'P' ou 'T'
 *   - nbCartes + 13 <= capaciteMax
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et rien n'est modifié
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Le paquet contient 13 cartes de plus (nbCartes augmente de 13)
 */

//***********************************************************************************************************************************************************************************
// 			Famille 2 - Getters et validité
//***********************************************************************************************************************************************************************************
bool estInitialise(const PaquetCartes& paquet);
/*
 * But :  Savoir si le paquet a été initialisé (utilisée par les autres primitives pour vérifier leurs pré-conditions)
 *
 * Paramètres :
 *   - paquet          : le paquet testé
 * Pré-conditions :
 *   - Aucune
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si 1 <= capaciteMax <= MAX_CARTES et nbCartes <= capaciteMax, faux sinon
 */
unsigned int getCapaciteMax(const PaquetCartes& paquet);
/*
 * But :  Obtenir la capacité max du paquet selon le jeu
 *
 * Paramètres :
 *   - paquet          : le paquet dont on utilise le nombre maximal de cartes
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat vaut 0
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
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat vaut 0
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
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est le caractère nul '\0'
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
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est faux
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
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est faux
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si 1 <= position <= nbCartes + 1 (dessous compris), faux sinon
 */
//***********************************************************************************************************************************************************************************
// 			Famille 3 - Getters et setters des cartes
//***********************************************************************************************************************************************************************************
bool estCarteValide(const Carte& carte);
/*
 * But :  Savoir si une carte est valide (utilisée par les autres primitives pour vérifier leurs pré-conditions)
 *
 * Paramètres :
 *   - carte		: la carte testée
 * Pré-conditions :
 *   - Aucune
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si la valeur est entre as et roi et le symbole vaut 'C', 'K', 'P' ou 'T', faux sinon
 */
numCarte getValeurCarte(const Carte& carte);
/*
 * But :  Renvoyer la valeur (numéro) de la carte
 *
 * Paramètres :
 *   - carte		: carte dont on récupère la valeur
 * Pré-conditions :
 *   - La carte est valide (valeur de as à roi, symbole 'C', 'K', 'P' ou 'T')
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat vaut 0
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
 *   - La carte est valide (valeur de as à roi, symbole 'C', 'K', 'P' ou 'T')
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est le caractère nul '\0'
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
 *   - La carte est valide (valeur de as à roi, symbole 'C', 'K', 'P' ou 'T')
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est faux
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
 *   - La carte est valide (valeur de as à roi, symbole 'C', 'K', 'P' ou 'T')
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et rien n'est modifié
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
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est faux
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
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est faux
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
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat vaut 0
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
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat vaut 0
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
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat vaut 0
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
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et rien n'est modifié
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
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et rien n'est modifié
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
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et rien n'est modifié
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
 *   - Le paquet a été initialisé
 *   - pos1 et pos2 sont des positions valides
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et rien n'est modifié
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Les cartes en pos1 et pos2 sont permutées, les autres inchangées
 */

void melanger(PaquetCartes& paquet);
/*
 * But :  Mélanger aléatoirement les cartes du paquet (algorithme de Fisher-Yates)
 *
 * Paramètres :
 *   - paquet          : le paquet à mélanger
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et rien n'est modifié
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Mêmes cartes (avec leur visibilité) dans un ordre aléatoire, nbCartes inchangé
 *   - Un paquet de 0 ou 1 carte n'est pas modifié
 * Remarque : appeler srand une fois au début du programme, sinon le mélange est toujours le même
 */

//***********************************************************************************************************************************************************************************
// 			Famille 6 - Ajout / retrait de cartes
//***********************************************************************************************************************************************************************************
void ajouterDessous(PaquetCartes& paquet, const Carte& carte);
/*
 * But :  Ajouter une carte sous le paquet
 *
 * Paramètres :
 *   - paquet          : le paquet auquel on ajoute la carte
 *   - carte           : la carte à ajouter
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - Le paquet n'est pas plein (nbCartes < capaciteMax)
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et rien n'est modifié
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
 *   - Le paquet a été initialisé
 *   - Le paquet n'est pas vide (nbCartes > 0)
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et rien n'est modifié
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - carte contient l'ancienne dernière carte, nbCartes diminue de 1
 */
void insererCarte(PaquetCartes& paquet, unsigned short int position, numCarte valeur, char enseigne, bool estVisible);
/*
 * But :  Insérer une carte à une position donnée en décalant d'un rang vers la droite les cartes situées à partir de cette position
 *
 * Paramètres :
 *   - paquet          : le paquet dans lequel on insère la carte
 *   - position        : la position que prendra la nouvelle carte
 *   - valeur          : la valeur de la carte (as à roi)
 *   - enseigne        : le symbole de la carte ('C', 'K', 'P' ou 'T')
 *   - estVisible      : vrai si la carte est face visible, faux sinon
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - Le paquet n'est pas plein (nbCartes < capaciteMax)
 *   - 1 <= position <= nbCartes + 1
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et rien n'est modifié
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - La carte est en position "position", nbCartes augmente de 1
 *   - Les cartes qui étaient aux positions >= position sont décalées d'un rang vers la droite
 */
void ajouterDessus(PaquetCartes& paquet, numCarte valeur, char enseigne, bool estVisible);
/*
 * But :  Ajouter une carte sur le dessus du paquet (en position 1)
 *
 * Paramètres :
 *   - paquet          : le paquet auquel on ajoute la carte
 *   - valeur          : la valeur de la carte (as à roi)
 *   - enseigne        : le symbole de la carte ('C', 'K', 'P' ou 'T')
 *   - estVisible      : vrai si la carte est face visible, faux sinon
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - Le paquet n'est pas plein (nbCartes < capaciteMax)
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et rien n'est modifié
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - La carte est en position 1, nbCartes augmente de 1, les autres cartes sont décalées d'un rang
 */
void retirerCarte(PaquetCartes& paquet, unsigned short int position, numCarte& valeur, char& enseigne, bool& estVisible);
/*
 * But :  Retirer la carte située à une position donnée et récupérer ses informations
 *
 * Paramètres :
 *   - paquet          : le paquet dont on retire la carte
 *   - position        : la position de la carte à retirer
 *   - valeur          : (sortie) reçoit la valeur de la carte retirée
 *   - enseigne        : (sortie) reçoit le symbole de la carte retirée
 *   - estVisible      : (sortie) reçoit la visibilité de la carte retirée
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - 1 <= position <= nbCartes
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et rien n'est modifié
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - valeur, enseigne et estVisible décrivent la carte retirée, nbCartes diminue de 1
 *   - Les cartes qui suivaient sont décalées d'un rang vers la gauche
 */
void piocherDessus(PaquetCartes& paquet, numCarte& valeur, char& enseigne, bool& estVisible);
/*
 * But :  Piocher (retirer) la carte du dessus du paquet (position 1)
 *
 * Paramètres :
 *   - paquet          : le paquet dans lequel on pioche
 *   - valeur          : (sortie) reçoit la valeur de la carte piochée
 *   - enseigne        : (sortie) reçoit le symbole de la carte piochée
 *   - estVisible      : (sortie) reçoit la visibilité de la carte piochée
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - Le paquet n'est pas vide (nbCartes > 0)
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et rien n'est modifié
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Les paramètres de sortie décrivent l'ancienne carte du dessus, nbCartes diminue de 1
 */
//***********************************************************************************************************************************************************************************
// 			Famille 7 - Observateurs de recherche, d'ordre et de séries
//***********************************************************************************************************************************************************************************
unsigned short int rechercherCarte(const PaquetCartes& paquet, numCarte numRechercher, char symboleRechercher);
/*
 * But :  Trouver la position de la première carte ayant un numéro et un symbole donnés
 *
 * Paramètres :
 *   - paquet             : le paquet parcouru
 *   - numRechercher      : le numéro recherché (as à roi)
 *   - symboleRechercher  : le symbole recherché ('C', 'K', 'P' ou 'T')
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat vaut 0
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - La position (entre 1 et nbCartes) de la première carte trouvée, 0 si elle est absente
 *   - Le paquet est inchangé
 * Illustration : rechercherCarte(P1, sept, 'T') → 3 ; rechercherCarte(P1, sept, 'C') → 0
 */
bool contientNumero(const PaquetCartes& paquet, numCarte numRechercher);
/*
 * But :  Savoir si le paquet contient au moins une carte d'un numéro donné
 *        (As au Blackjack, paire au Pouilleux, valeur à jouer au Président)
 *
 * Paramètres :
 *   - paquet          : le paquet parcouru
 *   - numRechercher   : le numéro recherché (as à roi)
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est faux
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si au moins une carte a ce numéro, faux sinon
 *   - Le paquet est inchangé
 * Illustration : contientNumero(P1, as) → vrai ; contientNumero(P1, neuf) → faux
 */
bool estTrie(const PaquetCartes& paquet);
/*
 * But :  Vérifier si les cartes sont dans l'ordre croissant des numéros (de la position 1 à nbCartes)
 *
 * Paramètres :
 *   - paquet          : le paquet testé
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est faux
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si chaque carte a un numéro supérieur ou égal à celui de la carte précédente, faux sinon
 *   - Un paquet de 0 ou 1 carte est considéré trié
 *   - Le paquet est inchangé
 * Illustration : estTrie(P1) avec <1, 12, 7> → faux ; avec <1, 7, 12> → vrai
 */
bool existeSuite(const PaquetCartes& paquet, unsigned short int longueur);
/*
 * But :  Détecter si le paquet contient "longueur" cartes placées à la suite, de même symbole
 *        et aux numéros consécutifs (suite au Rami)
 *
 * Paramètres :
 *   - paquet          : le paquet parcouru
 *   - longueur        : le nombre de cartes que doit compter la suite
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - longueur >= 2
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est faux
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si une telle suite existe, faux sinon
 *   - Faux si longueur < 2 ou longueur > nbCartes
 *   - Le paquet est inchangé
 * Illustration : P = <4C, 5C, 6C, 9T> ; existeSuite(P, 3) → vrai ; existeSuite(P, 4) → faux
 */
bool contientCarte(const PaquetCartes& paquet, numCarte valeur, char enseigne);
/*
 * But :  Savoir si le paquet contient une carte de valeur et de symbole donnés
 *
 * Paramètres :
 *   - paquet          : le paquet parcouru
 *   - valeur          : la valeur recherchée (as à roi)
 *   - enseigne        : le symbole recherché ('C', 'K', 'P' ou 'T')
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est faux
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si une telle carte est dans le paquet, faux sinon ; le paquet est inchangé
 */
bool contientValeur(const PaquetCartes& paquet, numCarte valeur);
/*
 * But :  Savoir si le paquet contient au moins une carte d'une valeur donnée
 *
 * Paramètres :
 *   - paquet          : le paquet parcouru
 *   - valeur          : la valeur recherchée (as à roi)
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est faux
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si au moins une carte a cette valeur, faux sinon ; le paquet est inchangé
 */
bool contientEnseigne(const PaquetCartes& paquet, char enseigne);
/*
 * But :  Savoir si le paquet contient au moins une carte d'un symbole donné
 *
 * Paramètres :
 *   - paquet          : le paquet parcouru
 *   - enseigne        : le symbole recherché ('C', 'K', 'P' ou 'T')
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est faux
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si au moins une carte a ce symbole, faux sinon ; le paquet est inchangé
 */
bool toutesMemeEnseigne(const PaquetCartes& paquet);
/*
 * But :  Savoir si toutes les cartes du paquet ont le même symbole
 *
 * Paramètres :
 *   - paquet          : le paquet parcouru
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est faux
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si toutes les cartes ont le symbole de la première carte, faux sinon
 *   - Un paquet de 0 ou 1 carte donne vrai ; le paquet est inchangé
 */
bool estTrieParValeurCroissante(const PaquetCartes& paquet);
/*
 * But :  Savoir si les cartes sont rangées par valeur croissante (de la position 1 à nbCartes)
 *
 * Paramètres :
 *   - paquet          : le paquet parcouru
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est faux
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si chaque carte a une valeur >= à celle de la carte précédente, faux sinon
 *   - Un paquet de 0 ou 1 carte donne vrai ; le paquet est inchangé
 */
bool compteNCartesConsecutivesMemeEnseigne(const PaquetCartes& paquet, unsigned short int nbSeuil);
/*
 * But :  Savoir si le paquet contient au moins nbSeuil cartes placées à la suite et ayant le même symbole
 *
 * Paramètres :
 *   - paquet          : le paquet parcouru
 *   - nbSeuil         : le nombre de cartes consécutives recherché
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - nbSeuil >= 1
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est faux
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si une telle suite existe, faux sinon (faux aussi si nbSeuil < 1 ou nbSeuil > nbCartes)
 *   - Le paquet est inchangé
 */
bool compteNCartesConsecutivesMemeValeur(const PaquetCartes& paquet, unsigned short int nbSeuil);
/*
 * But :  Savoir si le paquet contient au moins nbSeuil cartes placées à la suite et ayant la même valeur
 *
 * Paramètres :
 *   - paquet          : le paquet parcouru
 *   - nbSeuil         : le nombre de cartes consécutives recherché
 * Pré-conditions :
 *   - Le paquet a été initialisé
 *   - nbSeuil >= 1
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et le résultat est faux
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Vrai si une telle suite existe, faux sinon (faux aussi si nbSeuil < 1 ou nbSeuil > nbCartes)
 *   - Le paquet est inchangé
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
 *   - Si une pré-condition n'est pas respectée : un message d'erreur est affiché et seul ce message est affiché
 *
 * Valeur résultante quand aucune exception n'est déclenchée :
 *   - Affichage à l'écran, le paquet est inchangé
 */

#endif