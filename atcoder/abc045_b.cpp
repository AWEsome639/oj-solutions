#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input decks for Alice, Bob, and Charlie
    string S_A, S_B, S_C;
    cin >> S_A >> S_B >> S_C;

    // Indices for the top card of each player's deck
    int idxA = 0, idxB = 0, idxC = 0;

    // Current player: 'a' for Alice, 'b' for Bob, 'c' for Charlie
    char turn = 'a';

    while (true) {
        if (turn == 'a') {
            // If Alice's deck is empty, Alice wins
            if (idxA == (int)S_A.size()) {
                cout << 'A' << endl;
                return 0;
            }
            // Discard top card and set next turn
            turn = S_A[idxA++];
        } else if (turn == 'b') {
            // If Bob's deck is empty, Bob wins
            if (idxB == (int)S_B.size()) {
                cout << 'B' << endl;
                return 0;
            }
            // Discard top card and set next turn
            turn = S_B[idxB++];
        } else if (turn == 'c') {
            // If Charlie's deck is empty, Charlie wins
            if (idxC == (int)S_C.size()) {
                cout << 'C' << endl;
                return 0;
            }
            // Discard top card and set next turn
            turn = S_C[idxC++];
        }
    }
}
