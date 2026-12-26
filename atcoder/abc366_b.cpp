#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<string> S(N);
    int M = 0; // Maximum length
    for (int i = 0; i < N; ++i) {
        cin >> S[i];
        if ((int)S[i].size() > M) M = S[i].size();
    }

    // Prepare the answer: M strings, each of length N (to be trimmed later)
    vector<string> T(M, string(N, '*'));

    // Fill T[j][N-i-1] = S[i][j] if exists
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < (int)S[i].size(); ++j) {
            T[j][N - i - 1] = S[i][j];
        }
    }

    // For each T_j, remove trailing '*'s
    for (int j = 0; j < M; ++j) {
        string &row = T[j];
        int last = N - 1;
        while (last >= 0 && row[last] == '*') --last;
        cout << row.substr(0, last + 1) << '\n';
    }

    return 0;
}
