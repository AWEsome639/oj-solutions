#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int X, Y;
    cin >> X >> Y;
    // find which team is behind
    if (X < Y) {
        // if X is behind, check if X+3 > Y
        if (X + 3 > Y) cout << "Yes" << endl;
        else cout << "No" << endl;
    } else {
        // if Y is behind, check if Y+3 > X
        if (Y + 3 > X) cout << "Yes" << endl;
        else cout << "No" << endl;
    }
    return 0;
}
