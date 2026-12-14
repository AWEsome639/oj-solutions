#include <bits/stdc++.h>
using namespace std;

int main() {
    int s, t;
    char name[10];
    scanf("%d %s %d", &s, name, &t);
    bool aliceFirst = (name[0] == 'A');
    bool aliceKnows = (t % 2 == 0) ? aliceFirst : !aliceFirst;

    const int U = 1500;
    vector<int> M, N, P, S;
    for (int m = s; m <= U; m++)
        for (int n = m; n <= U; n++) {
            M.push_back(m); N.push_back(n);
            P.push_back(m * n); S.push_back(m + n);
        }
    int sz = (int)M.size();
    vector<char> alive(sz, 1);

    for (int r = 0; r < t; r++) {
        bool aliceTurn = (r % 2 == 0) ? aliceFirst : !aliceFirst;
        unordered_map<int, int> cnt;
        cnt.reserve(sz * 2);
        for (int i = 0; i < sz; i++) if (alive[i]) {
            int key = aliceTurn ? P[i] : S[i];
            cnt[key]++;
        }
        for (int i = 0; i < sz; i++) if (alive[i]) {
            int key = aliceTurn ? P[i] : S[i];
            if (cnt[key] == 1) alive[i] = 0;
        }
    }
    // the knower's announcement filters further
    unordered_map<int, int> kc, oc;
    for (int i = 0; i < sz; i++) if (alive[i]) {
        int k = aliceKnows ? P[i] : S[i];
        kc[k]++;
    }
    vector<char> after(sz, 0);
    for (int i = 0; i < sz; i++) if (alive[i]) {
        int k = aliceKnows ? P[i] : S[i];
        if (kc[k] == 1) after[i] = 1;
    }
    for (int i = 0; i < sz; i++) if (after[i]) {
        int o = aliceKnows ? S[i] : P[i];
        oc[o]++;
    }

    int bestSum = INT_MAX, bestM = INT_MAX;
    for (int i = 0; i < sz; i++) if (after[i]) {
        int o = aliceKnows ? S[i] : P[i];
        if (oc[o] == 1) {
            if (S[i] < bestSum || (S[i] == bestSum && M[i] < bestM)) {
                bestSum = S[i]; bestM = M[i];
            }
        }
    }
    int bestN = bestSum - bestM;
    printf("%d %d\n", bestM, bestN);
    return 0;
}
// Time: O(t U^2), Memory: O(U^2)
