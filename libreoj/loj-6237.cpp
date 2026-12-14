#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

struct Mat { long long a, b, c, d; };

Mat mul(const Mat &A, const Mat &B) {
    Mat R;
    R.a = (A.a * B.a + A.b * B.c) % MOD;
    R.b = (A.a * B.b + A.b * B.d) % MOD;
    R.c = (A.c * B.a + A.d * B.c) % MOD;
    R.d = (A.c * B.b + A.d * B.d) % MOD;
    return R;
}

Mat matpow(Mat A, long long e) {
    Mat R = {1, 0, 0, 1};
    while (e > 0) {
        if (e & 1) R = mul(R, A);
        A = mul(A, A);
        e >>= 1;
    }
    return R;
}

int main() {
    int H, W;
    long long K;
    cin >> H >> W >> K;
    vector<string> s(H);
    for (int i = 0; i < H; i++) cin >> s[i];
    long long N = 0;
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            if (s[i][j] == '#') N++;
    long long yoko = 0, tate = 0;
    for (int i = 0; i < H; i++)
        if (s[i][0] == '#' && s[i][W - 1] == '#') yoko++;
    for (int j = 0; j < W; j++)
        if (s[0][j] == '#' && s[H - 1][j] == '#') tate++;
    if (K <= 1) { cout << 1 << "\n"; return 0; }
    if (yoko > 0 && tate > 0) { cout << 1 << "\n"; return 0; }
    if (yoko == 0 && tate == 0) {
        long long base = N % MOD, r = 1, e = K - 1;
        while (e > 0) {
            if (e & 1) r = r * base % MOD;
            base = base * base % MOD;
            e >>= 1;
        }
        cout << r << "\n";
        return 0;
    }
    long long adj = 0;
    Mat A = {N % MOD, 0, 0, 0};
    if (yoko > 0) {
        for (int i = 0; i < H; i++)
            for (int j = 0; j + 1 < W; j++)
                if (s[i][j] == '#' && s[i][j + 1] == '#') adj++;
        A.b = (MOD - adj % MOD) % MOD;
        A.d = yoko % MOD;
    } else {
        for (int i = 0; i + 1 < H; i++)
            for (int j = 0; j < W; j++)
                if (s[i][j] == '#' && s[i + 1][j] == '#') adj++;
        A.b = (MOD - adj % MOD) % MOD;
        A.d = tate % MOD;
    }
    Mat R = matpow(A, K - 1);
    cout << (R.a + R.b) % MOD << "\n";
    return 0;
}
// Time: O(HW + log K), Memory: O(HW)
