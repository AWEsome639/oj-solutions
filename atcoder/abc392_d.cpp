#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<int> K(N);
    vector<vector<int>> A(N);
    for (int i = 0; i < N; i++) {
        cin >> K[i];
        A[i].resize(K[i]);
        for (int j = 0; j < K[i]; j++) {
            cin >> A[i][j];
        }
    }

    // For each die, build a frequency map of its face values.
    vector<map<int, int>> freq(N);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < K[i]; j++) {
            freq[i][A[i][j]]++;
        }
    }

    double best = 0.0;
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            // Count matching pairs: sum over common values of cnt_i * cnt_j.
            long long match = 0;
            // Iterate over the smaller map.
            if (freq[i].size() > freq[j].size()) {
                for (auto &p : freq[j]) {
                    auto it = freq[i].find(p.first);
                    if (it != freq[i].end()) {
                        match += (long long)it->second * p.second;
                    }
                }
            } else {
                for (auto &p : freq[i]) {
                    auto it = freq[j].find(p.first);
                    if (it != freq[j].end()) {
                        match += (long long)p.second * it->second;
                    }
                }
            }
            double prob = (double)match / ((double)K[i] * (double)K[j]);
            if (prob > best) best = prob;
        }
    }

    cout << fixed << setprecision(15) << best << "\n";
    return 0;
}
