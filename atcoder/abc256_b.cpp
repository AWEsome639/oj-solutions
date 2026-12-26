#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> A(N);
    for(int i = 0; i < N; ++i) cin >> A[i];

    // squares[i]: number of pieces on Square i (0 <= i <= 3)
    int squares[4] = {0, 0, 0, 0};
    int P = 0;

    for(int i = 0; i < N; ++i) {
        // Put a piece on Square 0
        squares[0] += 1;

        // Prepare next state after moving pieces
        int next[4] = {0, 0, 0, 0};
        for(int j = 3; j >= 0; --j) {
            if(squares[j] > 0) {
                int dest = j + A[i];
                if(dest >= 4) {
                    // Remove the piece(s), add to P
                    P += squares[j];
                } else {
                    // Move to destination square
                    next[dest] += squares[j];
                }
            }
        }
        // Update squares
        for(int j = 0; j < 4; ++j) squares[j] = next[j];
    }

    cout << P << endl;
    return 0;
}
