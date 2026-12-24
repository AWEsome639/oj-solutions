#include <bits/stdc++.h>
using namespace std;

// Compare the forecast and actual weather for 3 days
int main() {
    string S, T;
    cin >> S >> T;
    int correct = 0;
    for (int i = 0; i < 3; ++i) {
        if (S[i] == T[i]) ++correct;
    }
    cout << correct << endl;
    return 0;
}
