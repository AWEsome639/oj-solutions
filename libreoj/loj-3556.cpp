#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; cin >> N;
    vector<vector<pair<int,int>>> lines;
    for (int phase = 0; phase < N; phase++) {
        vector<pair<int,int>> v;
        int start = (phase % 2 == 0) ? 0 : 1;
        for (int i = start; i + 1 < N; i += 2) v.push_back({i + 1, i + 2});
        if (!v.empty()) lines.push_back(v);
    }
    cout << lines.size() << "\n";
    for (size_t k = 0; k < lines.size(); k++) {
        for (size_t j = 0; j < lines[k].size(); j++) {
            if (j) cout << " ";
            cout << "CMPSWP R" << lines[k][j].first << " R" << lines[k][j].second;
        }
        cout << "\n";
    }
    return 0;
}
// Time: O(N^2), Memory: O(N^2)
