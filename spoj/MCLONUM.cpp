#include <bits/stdc++.h>
using namespace std;

string buildAnswer(const string &A, const string &B, int pos, int digit, bool increasing) {
    int cnt[10] = {0};
    for (char ch : B) {
        ++cnt[ch - '0'];
    }

    string res;
    for (int i = 0; i < pos; ++i) {
        res.push_back(A[i]);
        --cnt[A[i] - '0'];
    }

    res.push_back(char('0' + digit));
    --cnt[digit];

    if (increasing) {
        for (int d = 0; d <= 9; ++d) {
            for (int k = 0; k < cnt[d]; ++k) {
                res.push_back(char('0' + d));
            }
        }
    } else {
        for (int d = 9; d >= 0; --d) {
            for (int k = 0; k < cnt[d]; ++k) {
                res.push_back(char('0' + d));
            }
        }
    }

    return res;
}

string solveGreaterOrEqual(const string &A, const string &B) {
    int n = (int)A.size();
    int cnt[10] = {0};
    for (char ch : B) {
        ++cnt[ch - '0'];
    }

    int bestPos = -1;
    int bestDigit = -1;

    for (int i = 0; i < n; ++i) {
        int a = A[i] - '0';

        // Try the smallest digit greater than A[i] at this position.
        for (int d = a + 1; d <= 9; ++d) {
            if (cnt[d] > 0) {
                bestPos = i;
                bestDigit = d;
                break;
            }
        }

        if (cnt[a] == 0) {
            break;
        }

        --cnt[a];

        if (i == n - 1) {
            return A;
        }
    }

    if (bestPos == -1) {
        return "0";
    }

    return buildAnswer(A, B, bestPos, bestDigit, true);
}

string solveLess(const string &A, const string &B) {
    int n = (int)A.size();
    int cnt[10] = {0};
    for (char ch : B) {
        ++cnt[ch - '0'];
    }

    int bestPos = -1;
    int bestDigit = -1;

    for (int i = 0; i < n; ++i) {
        int a = A[i] - '0';

        // Try the largest digit smaller than A[i] at this position.
        for (int d = a - 1; d >= 0; --d) {
            if (cnt[d] > 0 && (i > 0 || d != 0)) {
                bestPos = i;
                bestDigit = d;
                break;
            }
        }

        if (cnt[a] == 0) {
            break;
        }

        --cnt[a];
    }

    if (bestPos == -1) {
        return "0";
    }

    return buildAnswer(A, B, bestPos, bestDigit, false);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string A, B;
    while (cin >> A >> B) {
        cout << solveGreaterOrEqual(A, B) << '\n';
        cout << solveLess(A, B) << '\n';
    }

    return 0;
}
