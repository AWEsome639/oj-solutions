#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n) {
        if (n == 0) break;
        cin.ignore(); // consume newline after n

        unordered_set<string> insignificant;
        for (int i = 0; i < n; ++i) {
            string w;
            getline(cin, w);
            insignificant.insert(w);
        }

        string line;
        while (getline(cin, line)) {
            if (line == "LAST CASE") break;

            istringstream iss(line);
            string abbr;
            iss >> abbr;

            vector<string> words;
            string w;
            while (iss >> w) {
                words.push_back(w);
            }

            vector<string> sig;
            for (const string& w : words) {
                if (insignificant.find(w) == insignificant.end()) {
                    sig.push_back(w);
                }
            }

            string A = abbr;
            for (char& c : A) c = toupper(c);
            int L = (int)A.size();

            vector<long long> dp(L + 1, 0);
            dp[0] = 1;

            for (const string& w : sig) {
                string W = w;
                for (char& c : W) c = toupper(c);

                vector<long long> ndp(L + 1, 0);

                for (int j = 0; j < L; ++j) {
                    if (dp[j] == 0) continue;
                    int rem = L - j;
                    vector<long long> f(rem + 1, 0);
                    f[0] = 1;

                    for (char c : W) {
                        for (int k = rem; k >= 1; --k) {
                            if (A[j + k - 1] == c) {
                                f[k] += f[k - 1];
                            }
                        }
                    }

                    for (int k = 1; k <= rem; ++k) {
                        if (f[k] != 0) {
                            ndp[j + k] += dp[j] * f[k];
                        }
                    }
                }

                dp = move(ndp);
            }

            long long ways = dp[L];
            if (ways > 0) {
                cout << abbr << " can be formed in " << ways << " ways\n";
            } else {
                cout << abbr << " is not a valid abbreviation\n";
            }
        }
    }

    return 0;
}
