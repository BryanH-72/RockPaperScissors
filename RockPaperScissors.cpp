#include <iostream>
#include <string>
#include <random>
using namespace std;

// Function prototypes
string getPlayerChoice();
string getComputerChoice();
string determineWinner(const string& player, const string& computer);
void updateScores(const string& winner, int& playerScore, int& computerScore);
void displayWinner(int playerScore, int computerScore);

int main() {
    int playerScore = 0, computerScore = 0;
    string playerChoice, computerChoice, roundWinner;

    cout << "==============================\n";
    cout << "   Rock, Paper, Scissors!\n";
    cout << "==============================\n";
    cout << "Type 'rock', 'paper', 'scissors', or 'quit' to end.\n\n";

    while (true) {
        playerChoice = getPlayerChoice();

        if (playerChoice == "quit") {
            cout << "\nEnding...\n";
            displayWinner(playerScore, computerScore);
            break;
        }

        computerChoice = getComputerChoice();
        cout << "Computer chose: " << computerChoice << endl;

        roundWinner = determineWinner(playerChoice, computerChoice);

        if (roundWinner == "draw") {
            cout << "This round is a draw. Nobody scores.\n";
        }
        else if (roundWinner == "player") {
            cout << "You won this round.\n";
        }
        else {
            cout << "The computer takes this round.\n";
        }

        updateScores(roundWinner, playerScore, computerScore);

        cout << "Current Score -> You: " << playerScore
            << " | Computer: " << computerScore << "\n\n";
    }

    cout << "Thanks for playing!\n";
    return 0;
}

// Ask the player for input and validate
string getPlayerChoice() {
    string choice;
    while (true) {
        cout << "Your choice: ";
        cin >> choice;

        // Convert to lowercase
        for (char& c : choice) {
            if (c >= 'A' && c <= 'Z') {
                c = c - 'A' + 'a';
            }
        }

        if (choice == "rock" || choice == "paper" ||
            choice == "scissors" || choice == "quit") {
            return choice;
        }
        else {
            cout << "Invalid choice. Please enter rock, paper, scissors, or quit.\n";
        }
    }
}

// Random computer choice
string getComputerChoice() {
    random_device rd;

    uniform_int_distribution<int> dist(1, 3);

    int num = dist(rd);
    if (num == 1) return "rock";
    else if (num == 2) return "paper";
    else return "scissors";
}

// Decide who wins the round
string determineWinner(const string& player, const string& computer) {
    if (player == computer) return "draw";

    if ((player == "rock" && computer == "scissors") ||
        (player == "scissors" && computer == "paper") ||
        (player == "paper" && computer == "rock")) {
        return "player";
    }
    else {
        return "computer";
    }
}

// Update scores based on round winner
void updateScores(const string& winner, int& playerScore, int& computerScore) {
    if (winner == "player") playerScore++;
    else if (winner == "computer") computerScore++;
}

// Show the final results
void displayWinner(int playerScore, int computerScore) {
    cout << "\n===== Final Results =====\n";
    cout << "You: " << playerScore << " | Computer: " << computerScore << endl;

    if (playerScore > computerScore) {
        cout << "Congratulations! You won!\n";
    }
    else if (computerScore > playerScore) {
        cout << "Computer wins! Better luck next time.\n";
    }
    else {
        cout << "Tie game!\n";
    }
}
