#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    while (T--) {
        string s;
        getline(cin, s);
        // strip trailing newline / carriage return
        while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();

        int n = (int)s.size();
        if (n == 0) {
            cout << "YES\n";
            continue;
        }

        // Manacher even radii d2
        vector<int> d2(n, 0);
        int l = 0, r = -1;
        for (int i = 0; i < n; ++i) {
            int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
            while (i + k < n && i - k - 1 >= 0 && s[i + k] == s[i - k - 1]) ++k;
            d2[i] = k;
            if (i + k - 1 > r) {
                l = i - k;
                r = i + k - 1;
            }
        }

        // nextPos[pos] = minimal end (exclusive) of an even palindrome starting at pos
        vector<int> nextPos(n, -1);
        priority_queue<int, vector<int>, greater<int>> pq; // min-heap of centers

        for (int pos = n - 1; pos >= 0; --pos) {
            int c = pos + 1;
            if (c <= n - 1 && c - d2[c] <= pos) {
                pq.push(c);
            }
            while (!pq.empty() && pq.top() - d2[pq.top()] > pos) {
                pq.pop();
            }
            if (!pq.empty()) {
                int cmin = pq.top();
                nextPos[pos] = 2 * cmin - pos;
            }
        }

        // Greedy walk
        int pos = 0;
        bool ok = true;
        while (pos < n) {
            if (nextPos[pos] == -1 || nextPos[pos] <= pos) {
                ok = false;
                break;
            }
            pos = nextPos[pos];
        }
        cout << (ok ? "YES" : "NO") << '\n';
    }

    return 0;
}
