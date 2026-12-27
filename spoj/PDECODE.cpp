#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long m;
    while (cin >> n >> m) {
        if (n == 0 && m == 0) break;
        vector<int> p(n);
        for (int i = 0; i < n; ++i) {
            cin >> p[i];
            --p[i];
        }
        string encoded;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, encoded);
        // encoded length should be n, but may have spaces; just use n chars
        encoded = encoded.substr(0, n);

        vector<bool> visited(n, false);
        string original(n, ' ');

        for (int i = 0; i < n; ++i) {
            if (!visited[i]) {
                vector<int> cyc;
                int cur = i;
                while (!visited[cur]) {
                    visited[cur] = true;
                    cyc.push_back(cur);
                    cur = p[cur];
                }
                int L = (int)cyc.size();
                int shift = (int)(m % L);
                for (int k = 0; k < L; ++k) {
                    int src = cyc[(k - shift + L) % L];
                    original[cyc[k]] = encoded[src];
                }
            }
        }

        cout << original << '\n';
    }

    return 0;
}
