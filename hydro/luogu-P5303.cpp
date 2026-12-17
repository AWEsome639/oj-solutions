#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
const int STATES = 48;

struct Matrix {
    int a[STATES][STATES];

    Matrix() {
        memset(a, 0, sizeof(a));
    }
};

Matrix multiply(const Matrix &A, const Matrix &B) {
    Matrix C;

    for (int i = 0; i < STATES; ++i) {
        for (int k = 0; k < STATES; ++k) {
            if (A.a[i][k] == 0) continue;

            long long x = A.a[i][k];
            for (int j = 0; j < STATES; ++j) {
                if (B.a[k][j] == 0) continue;
                C.a[i][j] = (C.a[i][j] + x * B.a[k][j]) % MOD;
            }
        }
    }

    return C;
}

vector<int> applyMatrix(const vector<int> &v, const Matrix &M) {
    vector<int> result(STATES, 0);

    for (int i = 0; i < STATES; ++i) {
        if (v[i] == 0) continue;

        long long x = v[i];
        for (int j = 0; j < STATES; ++j) {
            if (M.a[i][j] == 0) continue;
            result[j] = (result[j] + x * M.a[i][j]) % MOD;
        }
    }

    return result;
}

// State:
// inMask   = cells already covered by horizontal dominoes from the left
// prevMono = cells containing a 1x1 block in the previous column
// used     = number of 1x1 blocks already placed
int getId(int inMask, int prevMono, int used) {
    return (used * 4 + prevMono) * 4 + inMask;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Matrix base;

    for (int used = 0; used <= 2; ++used) {
        for (int prevMono = 0; prevMono < 4; ++prevMono) {
            for (int inMask = 0; inMask < 4; ++inMask) {
                int from = getId(inMask, prevMono, used);
                int freeMask = 3 ^ inMask;

                auto add = [&](int nextIn, int nextPrev, int addUsed) {
                    if (used + addUsed > 2) return;

                    int to = getId(nextIn, nextPrev, used + addUsed);
                    ++base.a[from][to];
                };

                if (freeMask == 0) {
                    // The whole column is already covered from the left.
                    add(0, 0, 0);
                } else if (freeMask == 3) {
                    // One vertical domino.
                    add(0, 0, 0);

                    // Two horizontal dominoes.
                    add(3, 0, 0);

                    // A 1x1 block in the upper cell, horizontal domino below.
                    if (!(prevMono & 1)) add(2, 1, 1);

                    // A 1x1 block in the lower cell, horizontal domino above.
                    if (!(prevMono & 2)) add(1, 2, 1);
                } else if (freeMask == 1) {
                    // Upper cell is free.
                    add(1, 0, 0);

                    if (!(prevMono & 1)) add(0, 1, 1);
                } else if (freeMask == 2) {
                    // Lower cell is free.
                    add(2, 0, 0);

                    if (!(prevMono & 2)) add(0, 2, 1);
                }
            }
        }
    }

    const int LOG = 31;
    vector<Matrix> power(LOG);
    power[0] = base;

    for (int i = 1; i < LOG; ++i) {
        power[i] = multiply(power[i - 1], power[i - 1]);
    }

    int T;
    cin >> T;

    while (T--) {
        long long n;
        cin >> n;

        vector<int> state(STATES, 0);
        state[getId(0, 0, 0)] = 1;

        for (int bit = 0; bit < LOG; ++bit) {
            if ((n >> bit) & 1LL) {
                state = applyMatrix(state, power[bit]);
            }
        }

        int answer = 0;
        for (int prevMono = 0; prevMono < 4; ++prevMono) {
            answer += state[getId(0, prevMono, 2)];
            if (answer >= MOD) answer -= MOD;
        }

        cout << answer << '\n';
    }

    return 0;
}
