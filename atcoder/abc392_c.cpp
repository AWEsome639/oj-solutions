#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<int> P(N + 1), Q(N + 1);
    for (int i = 1; i <= N; ++i) cin >> P[i];
    for (int i = 1; i <= N; ++i) cin >> Q[i];

    // bib_to_person[bib] = person wearing that bib
    vector<int> bib_to_person(N + 1);
    for (int i = 1; i <= N; ++i) {
        bib_to_person[Q[i]] = i;
    }

    vector<int> S(N + 1);
    for (int i = 1; i <= N; ++i) {
        int person = bib_to_person[i]; // person wearing bib i
        int target = P[person];        // person they stare at
        S[i] = Q[target];              // bib of that target
    }

    for (int i = 1; i <= N; ++i) {
        if (i > 1) cout << ' ';
        cout << S[i];
    }
    cout << '\n';

    return 0;
}
