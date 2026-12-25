#include <bits/stdc++.h>
// ASCII only comments

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<string> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    // Check for contradictions
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (i == j) {
                if (A[i][j] != '-') {
                    cout << "incorrect" << endl;
                    return 0;
                }
                continue;
            }
            char a = A[i][j];
            char b = A[j][i];
            if (a == 'W' && b != 'L') {
                cout << "incorrect" << endl;
                return 0;
            }
            if (a == 'L' && b != 'W') {
                cout << "incorrect" << endl;
                return 0;
            }
            if (a == 'D' && b != 'D') {
                cout << "incorrect" << endl;
                return 0;
            }
        }
    }
    cout << "correct" << endl;
    return 0;
}
