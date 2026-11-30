#include "Game.h"

#include <cstdlib>
#include <ctime>
#include <iostream>

using namespace std;

Game::Game(int maxNumber)
    : maxNumber(maxNumber), playerGuess(0), randomNumber(0), numOfGuesses(0)
{
    srand(static_cast<unsigned>(time(nullptr)));
    randomNumber = rand() % maxNumber + 1;
    cout << "GAME CONSTRUCTOR: object initialized with " << maxNumber
         << " as a maximum value" << endl;
}

Game::~Game()
{
    cout << "GAME DESTRUCTOR: object cleared from stack memory" << endl;
}

void Game::play()
{
    while (true) {
        cout << "Give your guess between 1-" << maxNumber << endl;
        cin >> playerGuess;
        numOfGuesses++;

        if (playerGuess < randomNumber) {
            cout << "Your guess is too small" << endl;
        // } else if (playerGuess > randomNumber) {
        //     cout << "Your guess is too big" << endl;
        } else {
            cout << "Your quess is right = " << playerGuess << endl;
            break;
        }
    }
    printGameResult();
}

void Game::printGameResult()
{
    cout << "You quessed the right answer = " << randomNumber
         << " with " << numOfGuesses << " quesses" << endl;
}
