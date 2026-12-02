#include "Game.h"
#include <iostream>

Game::Game() : Game (6,7) {}

Game::Game(int _rows, int _cols) {
	rows = _rows;
	cols = _cols;

	colscounter = new int[cols];

	grid = new int* [rows];
	for (int i = 0; i < rows; i++) {
		grid[i] = new int[cols];
	}

	joueurs = new char* [2];
	for (int i = 0; i < 2; i++) {
		joueurs[i] = new char[16];
		std::cout << "Joueur " << i + 1 << ", quel est votre nom?\n";
		std::cin.get(joueurs[i], 16, '\n');
		std::cin.ignore();
		joueurs[i][15] = '\0';

	}
	Reset();

}

// Fonctions
Game::~Game() {
	for (int i = 0; i < rows; i++) {
		delete[] grid[i];
	}
	for (int i = 0; i < 2; i++) {
		delete[] joueurs[i];
	}

	delete[] joueurs;
}

void Game::playGame(){

	int choix;
	printGrid();

	// Boucle de jeu principale
	while (!gameOver) {
		quiJoue = !quiJoue;
		GetValidChoice(&choix);

		gameOver = PlaceJetonThenCheck(choix);

		printGrid();
	}

	printGameResults();
}

void Game::CheckGrid(int col) {
	/*
	Verifications a faire:
	1. Verification horizontale
	2. Verification verticale
	3. Verification diago 1 (bas gauche)
	4. Verification diago 2 (bas droit)
	*/

	int scoreCoup[3] = { 0,0,0 };
	int indexOne, indexTwo;

	bool flag = false;

	int row = colscounter[col] - 1;

	// Etape 1
	// Clipping horizontale
	int _col; 
	if (col < 3)
		_col = 0;
	else
		_col = col - 3;

	for (int i = 0; i < 4 ; i++) {
		indexOne = grid[row][_col++];
		scoreCoup[indexOne]++;
	}

	if (scoreCoup[quiJoue] == 4) {
		gameWon = true;
		return;
	}

	// Boucle sur le reste de la rangee
	while (_col < col + 3 && _col < cols) {
		indexOne = grid[row][_col - 3];
		indexTwo = grid[row][_col++];

		// Modifier la valeur de scoreCoup
		scoreCoup[indexOne]--;
		scoreCoup[indexTwo]++;

		if (scoreCoup[quiJoue] == 4) {
			gameWon = true;
			return;
		}
	}

	scoreCoup[0] = scoreCoup[1] = scoreCoup[2] = 0;

	// Etape 2 - Verticale
	int _row = 0;

	if (row > 2) {
		_row = row;

		for (int i = 0; i < 4; i++) {
			indexOne = grid[_row--][col];
			scoreCoup[indexOne]++;
		}

		if (scoreCoup[quiJoue] == 4) {
			gameWon = true;
			return;
		}

		scoreCoup[0] = scoreCoup[1] = scoreCoup[2] = 0;
	}

	// Etape 3 - bas gauche a haut-droit
	_row = row - 3;
	_col = col - 3;

	// Clipping diago
	if (_row < 0) { _col = _col - _row; _row = 0;}
	if (_col < 0) { _row = _row - _col; _col = 0;}

	// Quatre premiers boucle
	for (int i = 0; i < 4; i++) {
		indexOne = grid[_row++][_col++];
		scoreCoup[indexOne]++;

		if (_row >= rows || _col >= cols) { flag = true; break; }

	}

	if (scoreCoup[quiJoue] == 4) {
		gameWon = true;
		return;
	}

	while (!flag && _row < rows && _col < cols && _row < row + 4 && _col < col + 4) {
		indexOne = grid[_row - 3][_col - 3];
		indexTwo = grid[_row++][_col++];

		scoreCoup[indexOne]--;
		scoreCoup[indexTwo]++;

		if (scoreCoup[quiJoue] == 4) {
			gameWon = true;
			return;
		}
	}

	scoreCoup[0] = scoreCoup[1] = scoreCoup[2] = 0;
	flag = false;

	// Etape 4 - bas droit a haut gauche
	_row = row - 3;
	_col = col + 3;

	//Clipping diago
	if (_row < 0) { _col = _col + _row; _row = 0; }
	if (_col >= cols) { _row = _row + (_col - cols + 1); _col = cols - 1; }

	// Quatre premiers cases
	for (int i = 0; i < 4; i++) {
		indexOne = grid[_row++][_col--];
		scoreCoup[indexOne]++;

		if (_row >= rows || _col < 0) { flag = true; break; }
	}

	if (scoreCoup[quiJoue] == 4) {
		gameWon = true;
		return;
	}

	while (!flag && _row < rows && _col >= 0 && _row > row - 4 && _col > col - 4) {

		indexOne = grid[_row - 3][_col + 3];
		indexTwo = grid[_row++][_col--];

		// Modifier scoreCoup

		scoreCoup[indexOne]--;
		scoreCoup[indexTwo]++;

		if (scoreCoup[quiJoue] == 4) {
			gameWon = true;
			return;
		}
	}




}

bool Game::PlaceJetonThenCheck(int col) {
	grid[colscounter[col]++][col] = quiJoue;
	
	CheckGrid(col); 

	coups++;

	return (gameWon || coups == maxCoups);
}

void Game::GetValidChoice(int* choix) {

	EChoiceStatus status = EChoiceStatus::DEFAULT; // == 0

	// Afficher le nom du joueur
	std::cout << joueurs[quiJoue] << " a vous de jouer!\n";

	while (status != EChoiceStatus::OK) {
		std::cout << "Dans quelle colonne voulez-vous jouer ?" << std::endl;
		std::cin >> *choix;

		status = GetChoiceStatus(*choix);
	}
}

EChoiceStatus Game::GetChoiceStatus(int choix) {

	// Verifier choix nombre entier
	if (!std::cin.good()) {

		std::cin.clear();
		std::cin.ignore(64, '\n');

		std::cout << "Votre choix doit etre un nombre entier!\n\n";
		return EChoiceStatus::INVALID_CHOICE;

	}

	// Verifier choix column valide
	if (cols <= choix || choix < 0) {
		std::cout << "Votre choix doit etre un nombre entier entre 0 et " << cols - 1 << " !\n\n";
		return EChoiceStatus::INVALID_COLUM_RANGE;
	}

	// Verifier colonne pleine
	if (colscounter[choix] == rows) {
		std::cout << "La colonne choisie est pleine! Refaites votre choix!n\n\n";
		return EChoiceStatus::INVALID_COLUMN_FULL;
	}
	return EChoiceStatus::OK;
	
}

void Game::printGrid() {
	for (int i = rows - 1; i >= 0; i--) {
		for (int j = 0; j < cols; j++) 
			std::cout << "----";
		std::cout << std::endl;

		for (int j = 0; j < cols; j++) 
			std::cout << "| " << symboles[grid[i][j]] << " ";
		std::cout << "|\n";
	}

	for (int i = 0; i < cols; i++) std::cout << "===="; std::cout << std::endl;
	for (int i = 0; i < cols; i++) std::cout << "  " << i << " "; std::cout << std::endl;
	for (int i = 0; i < cols; i++) std::cout << "===="; std::cout << "\n\n";
}

void Game::printGameResults() const {

	if (gameWon) {
		std::cout << "Felicitations " << joueurs[quiJoue] << ", vous avez gagne la partie!\n\n";
	}
	else {
		std::cout << "Partie nulle!\n\n";
	}
}

void Game::Reset() {
	quiJoue = 0;
	gameOver = 0;
	gameWon = 0;
	maxCoups = rows * cols;

	for (int i = 0; i < cols; i++) colscounter[i] = 0;

	for (int i = 0; i < rows; i++)
		for (int j = 0; j < cols; j++)
			grid[i][j] = 2;
}

bool Game::IsGameOver() const { return gameWon || gameOver; }  // Determiner si la partie est terminee

bool Game::IsColumnFull (int col) const { return colscounter[col] < rows; }
