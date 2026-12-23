#include <bits/stdc++.h>
using namespace std;

long long factExp(int n, int p) {
    long long e = 0;
    while (n > 0) {
        n /= p;
        e += n;
    }
    return e;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<int> primes;
    bool comp[1005] = {};
    for (int i = 2; i <= 1000; ++i) {
        if (!comp[i]) {
            primes.push_back(i);
            for (int j = i * i; j <= 1000; j += i) comp[j] = true;
        }
    }
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        string line;
        for (int i = 0; i <= N; ++i) {
            if (i) line.push_back('+');
            string coeffPart;
            if (i > 0 && i < N) {
                bool firstFactor = true;
                for (int p : primes) {
                    if (p > N) break;
                    long long e = factExp(N, p) - factExp(i, p) - factExp(N - i, p);
                    if (e > 0) {
                        if (!firstFactor) coeffPart.push_back('x');
                        firstFactor = false;
                        coeffPart += to_string(p);
                        if (e > 1) {
                            coeffPart.push_back('^');
                            coeffPart += to_string(e);
                        }
                    }
                }
            }
            string varPart;
            int eA = N - i, eB = i;
            if (eA > 0) {
                varPart.push_back('A');
                if (eA > 1) {
                    varPart.push_back('^');
                    varPart += to_string(eA);
                }
            }
            if (eB > 0) {
                varPart.push_back('B');
                if (eB > 1) {
                    varPart.push_back('^');
                    varPart += to_string(eB);
                }
            }
            if (!coeffPart.empty() && !varPart.empty()) {
                line += coeffPart;
                line.push_back('x');
                line += varPart;
            } else if (!coeffPart.empty()) {
                line += coeffPart;
            } else if (!varPart.empty()) {
                line += varPart;
            } else {
                line += '1';
            }
        }
        cout << line << '\n';
    }
    return 0;
}
