#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

int64 floor_div(int64 a, int64 b) {
    // b > 0
    int64 q = a / b;
    int64 r = a % b;
    if (r < 0) --q;
    return q;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T, P;
    while (cin >> T >> P) {
        if (T == 0 && P == 0) break;

        vector<int> solved(T, 0);
        vector<int64> base(T, 0);
        vector<int64> wrong(T, 0);

        for (int i = 0; i < T; ++i) {
            for (int j = 0; j < P; ++j) {
                string token;
                cin >> token;
                size_t slash = token.find('/');
                int A = stoi(token.substr(0, slash));
                string S = token.substr(slash + 1);
                if (S != "-") {
                    int s = stoi(S);
                    solved[i]++;
                    base[i] += s;
                    wrong[i] += (A - 1);
                }
            }
        }

        int64 lo = 1;
        int64 hi = (int64)4e18;
        bool feasible = true;

        for (int i = 0; i < T && feasible; ++i) {
            for (int j = i + 1; j < T && feasible; ++j) {
                if (solved[i] != solved[j]) continue;

                int64 pi = base[i] + 20 * wrong[i];
                int64 pj = base[j] + 20 * wrong[j];

                int left, right; // left should be ahead of right
                if (pi < pj) {
                    left = i; right = j;
                } else if (pi > pj) {
                    left = j; right = i;
                } else {
                    // equality constraint
                    int64 dw = wrong[i] - wrong[j];
                    int64 db = base[j] - base[i];
                    if (dw == 0) {
                        if (db != 0) feasible = false;
                    } else {
                        if (db % dw != 0) feasible = false;
                        int64 E = db / dw;
                        if (E < 1) feasible = false;
                        else {
                            lo = max(lo, E);
                            hi = min(hi, E);
                        }
                    }
                    continue;
                }

                // strict: penalty(left) < penalty(right)
                int64 dw = wrong[left] - wrong[right];
                int64 db = base[right] - base[left];
                // dw * E < db
                if (dw == 0) {
                    if (db <= 0) feasible = false;
                } else if (dw > 0) {
                    // E <= floor((db-1)/dw)
                    int64 bound = floor_div(db - 1, dw);
                    hi = min(hi, bound);
                } else {
                    // dw < 0, let d = -dw > 0
                    int64 d = -dw;
                    // d*E > -db  =>  E > (-db)/d
                    int64 bound = floor_div(-db, d) + 1;
                    lo = max(lo, bound);
                }
            }
        }

        if (!feasible) {
            // Should not happen because E=20 always works, but just in case
            cout << "0 0\n";
            continue;
        }

        if (hi >= (int64)4e18 / 2) {
            cout << lo << " *\n";
        } else {
            cout << lo << " " << hi << "\n";
        }
    }

    return 0;
}
