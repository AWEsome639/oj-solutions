#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // V: initial shampoo, A: father, B: mother, C: Takahashi
    int V, A, B, C;
    cin >> V >> A >> B >> C;
    while (true) {
        // Father's turn
        if (V < A) {
            cout << "F" << endl;
            return 0;
        }
        V -= A;
        // Mother's turn
        if (V < B) {
            cout << "M" << endl;
            return 0;
        }
        V -= B;
        // Takahashi's turn
        if (V < C) {
            cout << "T" << endl;
            return 0;
        }
        V -= C;
    }
}
