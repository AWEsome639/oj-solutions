#include <bits/stdc++.h>
using namespace std;

// Function to get the strength of a card
int strength(int x) {
    // 1 is the strongest, so assign it 14
    if (x == 1) return 14;
    return x;
}

int main() {
    int A, B;
    cin >> A >> B;
    int sa = strength(A);
    int sb = strength(B);
    if (sa > sb) {
        cout << "Alice" << endl;
    } else if (sa < sb) {
        cout << "Bob" << endl;
    } else {
        cout << "Draw" << endl;
    }
    return 0;
}
