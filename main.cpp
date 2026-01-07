#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <ctime>
using namespace std;

class Wordle {
private:
    string words[32];
    int wordCount;
    string targetWord;
    vector<string> guesses;
    vector<string> results;
    int attemptsLeft;
    
public:
    Wordle() : wordCount(32), attemptsLeft(6) {
        // Initialize words array safely
        words[0] = "ABOUT"; words[1] = "THEIR"; words[2] = "WOULD"; words[3] = "THERE";
        words[4] = "COULD"; words[5] = "OTHER"; words[6] = "AFTER"; words[7] = "FIRST";
        words[8] = "NEVER"; words[9] = "THESE"; words[10] = "THINK"; words[11] = "WHERE";
        words[12] = "BEING"; words[13] = "EVERY"; words[14] = "GREAT"; words[15] = "MIGHT";
        words[16] = "SHALL"; words[17] = "STILL"; words[18] = "THOSE"; words[19] = "WHILE";
        words[20] = "HEART"; words[21] = "WORLD"; words[22] = "HOUSE"; words[23] = "PLACE";
        words[24] = "RIGHT"; words[25] = "SMALL"; words[26] = "SOUND"; words[27] = "AGAIN";
        words[28] = "YOUNG"; words[29] = "MUSIC"; words[30] = "LIGHT"; words[31] = "WATER";
        
        srand(time(0));
        targetWord = words[rand() % wordCount];
    }
    
    string checkGuess(const string& guess) {
        string result(5, 'X');  // Initialize with 'X' (gray)
        string target = targetWord;
        
        // First pass: mark correct positions (green)
        for (int i = 0; i < 5; i++) {
            if (guess[i] == target[i]) {
                result[i] = 'G';
                target[i] = '*';  // Mark as used
            }
        }
        
        // Second pass: mark wrong positions (yellow)
        for (int i = 0; i < 5; i++) {
            if (result[i] != 'G') {  // Only check non-green letters
                for (int j = 0; j < 5; j++) {
                    if (target[j] == guess[i]) {
                        result[i] = 'Y';
                        target[j] = '*';
                        break;
                    }
                }
            }
        }
        
        return result;
    }
    
    void display() {
        system("clear");
        cout << "=== WORDLE ===" << endl;
        cout << "Guess the 5-letter word! Attempts left: " << attemptsLeft << endl;
        cout << "G = Green (correct), Y = Yellow (wrong position), X = Gray (not in word)" << endl << endl;
        
        for (size_t i = 0; i < guesses.size(); i++) {
            cout << guesses[i] << " -> ";
            for (int j = 0; j < 5; j++) {
                cout << guesses[i][j] << "(" << results[i][j] << ") ";
            }
            cout << endl;
        }
        cout << endl;
    }
    
    bool makeGuess(string guess) {
        transform(guess.begin(), guess.end(), guess.begin(), ::toupper);
        
        if (guess.length() != 5) {
            cout << "Word must be 5 letters!" << endl;
            return false;
        }
        
        string result = checkGuess(guess);
        guesses.push_back(guess);
        results.push_back(result);
        attemptsLeft--;
        
        return guess == targetWord;
    }
    
    void play() {
        string guess;
        bool won = false;
        
        while (attemptsLeft > 0 && !won) {
            display();
            cout << "Enter your guess: ";
            cin >> guess;
            
            if (guess == "quit") break;
            
            won = makeGuess(guess);
            
            if (won) {
                display();
                cout << "🎉 You got it: " << targetWord << "! 🎉" << endl;
                break;
            }
        }
        
        if (!won && attemptsLeft == 0) {
            display();
            cout << "Game over! The word was: " << targetWord << endl;
        }
    }
};

int main() {
    Wordle game;
    game.play();
    return 0;
}