#include <bits/stdc++.h>
using namespace std;

// Function to check if two strings differ by exactly one character
bool differ_by_one(const string& a, const string& b) {
    int diff = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        if (a[i] != b[i]) ++diff;
        if (diff > 1) return false;
    }
    return diff == 1;
}

int main() {
    int N, M;
    cin >> N >> M;
    vector<string> S(N);
    for (int i = 0; i < N; ++i) cin >> S[i];

    vector<int> perm(N);
    for (int i = 0; i < N; ++i) perm[i] = i;

    do {
        bool ok = true;
        for (int i = 0; i < N - 1; ++i) {
            if (!differ_by_one(S[perm[i]], S[perm[i+1]])) {
                ok = false;
                break;
            }
        }
        if (ok) {
            cout << "Yes" << endl;
            return 0;
        }
    } while (next_permutation(perm.begin(), perm.end()));

    cout << "No" << endl;
    return 0;
}
