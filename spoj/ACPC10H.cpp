#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    int caseNo = 1;
    while (getline(cin, line)) {
        bool blank = true;
        for (char ch : line) if (!isspace((unsigned char)ch)) { blank = false; break; }
        if (blank) continue;
        stringstream ss(line);
        long long T;
        string S;
        ss >> T >> S;
        if (T == 0) break;
        int N = (int)S.size();
        vector<int> a(N);
        iota(a.begin(), a.end(), 0);
        auto applyRound = [&](vector<int>& v, long long r) {
            vector<char> done(N, 0);
            for (int k = 0; k < N; ++k) {
                int idx = 0;
                while (done[v[idx]]) ++idx;
                int bean = v[idx];
                done[bean] = 1;
                long long s = r * (long long)N + k + 1;
                int target = (int)((idx + s % N) % N);
                v.erase(v.begin() + idx);
                v.insert(v.begin() + target, bean);
            }
        };
        long long q = T / N;
        int rem = (int)(T % N);
        map<vector<int>, long long> seen;
        vector<vector<int>> hist;
        long long r = 0;
        while (r < q && !seen.count(a)) {
            seen[a] = r;
            hist.push_back(a);
            applyRound(a, r);
            ++r;
        }
        if (r < q) {
            long long start = seen[a];
            long long len = r - start;
            long long idx = start + (q - start) % len;
            a = hist[(size_t)idx];
        }
        vector<char> done(N, 0);
        for (int k = 0; k < rem; ++k) {
            int idx = 0;
            while (done[a[idx]]) ++idx;
            int bean = a[idx];
            done[bean] = 1;
            long long s = q * (long long)N + k + 1;
            int target = (int)((idx + s % N) % N);
            a.erase(a.begin() + idx);
            a.insert(a.begin() + target, bean);
        }
        string out(N, ' ');
        for (int i = 0; i < N; ++i) out[i] = S[a[i]];
        cout << caseNo++ << ". " << out << "\n";
    }
    return 0;
}
