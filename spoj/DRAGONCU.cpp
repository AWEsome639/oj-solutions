#include <bits/stdc++.h>
using namespace std;

struct Trans {
    long long dx, dy;
    int rot;
};

Trans rotVec(const Trans& t, int r) {
    long long x = t.dx, y = t.dy;
    if (r == 0) return {x, y, t.rot};
    if (r == 1) return {-y, x, t.rot};
    if (r == 2) return {-x, -y, t.rot};
    return {y, -x, t.rot};
}

Trans compose(const Trans& A, const Trans& B) {
    Trans rb = rotVec(B, A.rot);
    return {A.dx + rb.dx, A.dy + rb.dy, (A.rot + B.rot) % 4};
}

Trans charT(char c) {
    if (c == '1') return {1, 0, 1};
    return {1, 0, 3};
}

Trans S[31], R[31];
long long len[31];

Trans prefix(int kind, int k, long long n) {
    if (n <= 0) return {0, 0, 0};
    if (k == 0) {
        return charT(kind == 0 ? '1' : '0');
    }
    long long L = len[k-1];
    if (n <= L) {
        return prefix(0, k-1, n);
    }
    Trans mid = charT(kind == 0 ? '1' : '0');
    if (n == L + 1) {
        return compose(S[k-1], mid);
    }
    Trans left = compose(S[k-1], mid);
    Trans right = prefix(1, k-1, n - L - 1);
    return compose(left, right);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    S[0] = {1, 0, 1};
    R[0] = {1, 0, 3};
    len[0] = 1;
    for (int k = 1; k <= 30; ++k) {
        len[k] = 2 * len[k-1] + 1;
        S[k] = compose(compose(S[k-1], charT('1')), R[k-1]);
        R[k] = compose(compose(S[k-1], charT('0')), R[k-1]);
    }

    long long n;
    while (cin >> n && n != -1) {
        Trans t = prefix(0, 30, n);
        cout << "(" << t.dx << "," << t.dy << ")\n";
    }
    return 0;
}
