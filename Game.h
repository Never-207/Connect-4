#pragma once
#include <iostream>
#include <string>
#include <stdlib.h>

enum EChoiceStatus { //comme un array mais pour les mots
	DEFAULT,
	OK,
	INVALID_CHOICE,
	INVALID_COLUM_RANGE,
	INVALID_COLUMN_FULL
};
class Game
{
public:
	Game();  //Constructeur par default
	Game(int, int); // Surcharge de constructeur (permet de choisir le nombre de lignes et de colonnes)

	~Game(); // Destructeur 
	bool IsGameOver() const;  // Trouver si la partie est terminee
	void Reset(); // Reinitialiser la partie
	void printGrid(); // Afficher la grille
	void printGameResults() const;
	void playGame();
	 
	
private:
	// Attributs
	int cols;
	int rows;
	int coups; // Compter le nb de coups joues
	int* colscounter; // Conter le nombre de jetons par colonne
	int maxCoups; //Nombre maximal de coups possibles
	int** grid; // Grille de jeu

	char symboles[3] = { 'x', 'o', ' ' }; // Symboles possibles 
	char** joueurs; //Nom des joueurs

	bool quiJoue; //Deterrminer quel joueur joue
	bool gameOver;
	bool gameWon;

	// Methodes
	void GetValidChoice(int*); // Permettre d'assurer un choix valide
	void CheckGrid(int);  // Verifier la grille
	EChoiceStatus GetChoiceStatus(int); // Permet de trouver le status du choix
	bool IsColumnFull(int) const;
	bool PlaceJetonThenCheck(int);  // Placer le jeton dans la grille et verifier le coup
};
