#include <bits/stdc++.h>
using namespace std;

// Function to check if T can be placed at position pos in S'
bool can_place(const string& S, const string& T, int pos) {
    for (int i = 0; i < (int)T.size(); ++i) {
        if (S[pos + i] != '?' && S[pos + i] != T[i]) {
            return false;
        }
    }
    return true;
}

// Function to build the candidate string by placing T at pos and replacing '?' with 'a'
string build_candidate(string S, const string& T, int pos) {
    for (int i = 0; i < (int)T.size(); ++i) {
        S[pos + i] = T[i];
    }
    for (char& c : S) {
        if (c == '?') c = 'a';
    }
    return S;
}

int main() {
    string S, T;
    cin >> S >> T;
    int n = S.size(), m = T.size();
    string answer = "";
    bool found = false;
    for (int i = 0; i <= n - m; ++i) {
        if (can_place(S, T, i)) {
            string candidate = build_candidate(S, T, i);
            if (!found || candidate < answer) {
                answer = candidate;
                found = true;
            }
        }
    }
    if (found) {
        cout << answer << endl;
    } else {
        cout << "UNRESTORABLE" << endl;
    }
    return 0;
}
