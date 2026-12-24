#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int N;
    long long S, D;
    cin >> N >> S >> D;
    bool can_damage = false;
    for (int i = 0; i < N; ++i) {
        long long X, Y;
        cin >> X >> Y;
        // Spell can do damage if X < S and Y > D
        if (X < S && Y > D) {
            can_damage = true;
        }
    }
    cout << (can_damage ? "Yes" : "No") << endl;
    return 0;
}
