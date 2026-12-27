#include <bits/stdc++.h>
using namespace std;

// Map team letter to index 0..4
int team_idx(char c) {
    return c - 'A';
}

// Compute Kendall tau distance between two rankings
int kendall_tau(const vector<int>& a, const vector<int>& b) {
    int pos_a[5], pos_b[5];
    for (int i = 0; i < 5; ++i) {
        pos_a[a[i]] = i;
        pos_b[b[i]] = i;
    }
    int cnt = 0;
    // For each unordered pair (i, j), i < j
    for (int i = 0; i < 5; ++i) {
        for (int j = i + 1; j < 5; ++j) {
            // If order differs, count
            bool order_a = pos_a[i] < pos_a[j];
            bool order_b = pos_b[i] < pos_b[j];
            if (order_a != order_b) ++cnt;
        }
    }
    return cnt;
}

int main() {
    int n;
    while (cin >> n && n != 0) {
        vector<vector<int>> rankings;
        for (int i = 0; i < n; ++i) {
            string line;
            cin >> line;
            vector<int> perm(5);
            for (int j = 0; j < 5; ++j) {
                perm[j] = team_idx(line[j]);
            }
            rankings.push_back(perm);
        }
        vector<int> best_perm;
        int best_val = INT_MAX;
        vector<int> perm = {0,1,2,3,4}; // ABCDE
        do {
            int sum = 0;
            for (const auto& r : rankings) {
                sum += kendall_tau(perm, r);
            }
            if (sum < best_val || (sum == best_val && (best_perm.empty() || perm < best_perm))) {
                best_val = sum;
                best_perm = perm;
            }
        } while (next_permutation(perm.begin(), perm.end()));
        string res(5, 'A');
        for (int i = 0; i < 5; ++i) res[i] += best_perm[i];
        cout << res << " is the median ranking with value " << best_val << "." << endl;
    }
    return 0;
}
