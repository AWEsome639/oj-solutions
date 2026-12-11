#include <bits/stdc++.h>
using namespace std;

struct Run {
    int color;
    int start;
};

int main() {
    int N;
    if (!(cin >> N)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    /* A_i can be as large as 1e9, so index by compressed rank, not by value. */
    vector<int> sorted = A;
    sort(sorted.begin(), sorted.end());
    sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());
    int K = (int)sorted.size();
    for (int i = 0; i < N; i++) A[i] = (int)(lower_bound(sorted.begin(), sorted.end(), A[i]) - sorted.begin());
    vector<Run> runs;
    runs.reserve(N);
    vector<vector<int> > hist((size_t)K);
    for (int i = 1; i <= N; i++) {
        int c = A[i - 1];
        if (hist[c].empty()) {
            Run r;
            r.color = c;
            r.start = i;
            runs.push_back(r);
            hist[c].push_back((int)runs.size() - 1);
        } else {
            int p = hist[c].back();
            for (int q = (int)runs.size() - 1; q > p; q--) {
                int x = runs[q].color;
                hist[x].pop_back();
            }
            runs.resize((size_t)p + 1);
        }
    }
    string out;
    out.reserve((size_t)N * 7);
    for (size_t r = 0; r < runs.size(); r++) {
        int end = (r + 1 < runs.size()) ? runs[r + 1].start - 1 : N;
        int len = end - runs[r].start + 1;
        string s = to_string(sorted[runs[r].color]);   /* rank -> original value */
        s += "\n";
        for (int k = 0; k < len; k++) out += s;
    }
    cout << out;
    return 0;
}
