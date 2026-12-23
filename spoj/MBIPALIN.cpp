#include <bits/stdc++.h>
using namespace std;

static long long formPalindrome(long long prefix, int len, int halfLen) {
    string s = to_string(prefix);
    while ((int)s.size() < halfLen) {
        s.insert(s.begin(), '0');
    }
    string p = s;
    for (int i = len / 2 - 1; i >= 0; --i) {
        p.push_back(s[i]);
    }

    long long value = 0;
    for (int i = 0; i < (int)p.size(); ++i) {
        value = value * 10 + (p[i] - '0');
    }
    return value;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    if (!(cin >> N >> M)) return 0;

    int L = N / 2;
    int halfLen = (L + 1) / 2;

    long long limit = 1;
    for (int i = 0; i < halfLen; ++i) {
        limit *= 10;
    }

    vector<int> freq((size_t)M, 0);

    for (long long p = 0; p < limit; ++p) {
        long long value = formPalindrome(p, L, halfLen);
        ++freq[value % M];
    }

    long long pow10 = 1 % M;
    for (int i = 0; i < L; ++i) {
        pow10 = (pow10 * 10) % M;
    }

    long long firstStart = 1;
    for (int i = 1; i < halfLen; ++i) {
        firstStart *= 10;
    }

    long long answer = 0;

    for (long long p = firstStart; p < limit; ++p) {
        long long value = formPalindrome(p, L, halfLen);
        long long rem = (value % M) * pow10 % M;
        long long need = (M - rem) % M;
        answer += freq[need];
    }

    cout << answer << '\n';
    return 0;
}
