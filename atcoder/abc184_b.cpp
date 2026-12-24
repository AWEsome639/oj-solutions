#include <bits/stdc++.h>
// Simple simulation as per problem statement
using namespace std;

int main() {
    int N, X;
    cin >> N >> X;
    string S;
    cin >> S;
    int points = X;
    for (char c : S) {
        if (c == 'o') {
            points++;
        } else {
            if (points > 0) points--;
        }
    }
    cout << points << endl;
    return 0;
}
