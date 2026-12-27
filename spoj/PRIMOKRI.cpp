#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAXP = 200000;
    vector<bool> isPrime(MAXP + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= MAXP; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= MAXP; j += i)
                isPrime[j] = false;
        }
    }
    vector<int> primes;
    for (int i = 2; i <= MAXP; ++i) {
        if (isPrime[i]) primes.push_back(i);
    }

    int N;
    while (cin >> N) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        for (int t = 0; t < N; ++t) {
            string s;
            getline(cin, s);
            if (!s.empty() && s.back() == '\r') s.pop_back();

            int L = (int)s.size();
            int lastPrime = primes[L - 1];
            string out(lastPrime, ' ');
            vector<char> isPrimePos(lastPrime + 1, 0);

            // Fill prime positions with reversed message
            for (int i = 0; i < L; ++i) {
                int pos = primes[i] - 1; // 0-based
                isPrimePos[pos] = 1;
                out[pos] = s[L - 1 - i];
            }

            // Collect non-space characters
            vector<char> fillChars;
            for (char c : s) {
                if (isalnum(c)) fillChars.push_back(c);
            }

            // Fill non-prime positions
            int idx = 0; // index in fillChars
            int cnt = 1; // how many times to copy current char
            for (int pos = 0; pos < lastPrime; ++pos) {
                if (!isPrimePos[pos]) { // non-prime position
                    if (idx < (int)fillChars.size()) {
                        out[pos] = fillChars[idx];
                        cnt--;
                        if (cnt == 0) {
                            idx++;
                            cnt = idx + 1;
                        }
                    } else {
                        // Should not happen, but fill with space
                        out[pos] = ' ';
                    }
                }
            }

            cout << out << '\n';
        }
    }

    return 0;
}
