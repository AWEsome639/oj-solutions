#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    // word -> list of article ids, appended in increasing order, no duplicates
    unordered_map<string, vector<int> > pos;
    pos.reserve(1 << 16);
    pos.max_load_factor(0.7f);

    for (int i = 1; i <= N; ++i) {
        int L;
        cin >> L;
        for (int j = 0; j < L; ++j) {
            string w;
            cin >> w;
            vector<int>& v = pos[w];
            // same article may repeat a word, keep only the first occurrence
            if (v.empty() || v.back() != i) v.push_back(i);
        }
    }

    int M;
    cin >> M;
    string q;
    for (int k = 0; k < M; ++k) {
        cin >> q;
        unordered_map<string, vector<int> >::iterator it = pos.find(q);
        if (it == pos.end()) {
            cout << '\n';
        } else {
            const vector<int>& v = it->second;
            for (size_t t = 0; t < v.size(); ++t) {
                if (t) cout << ' ';
                cout << v[t];
            }
            cout << '\n';
        }
    }
    return 0;
}
