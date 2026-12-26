#include <bits/stdc++.h>
using namespace std;

// 9 positions in the grid, indexed 0..8
// pos = i*3 + j

int main() {
    // Read input
    int c[9];
    for (int i = 0; i < 9; ++i) cin >> c[i];

    // All 8 lines: each is a vector of 3 positions
    vector<vector<int>> lines = {
        {0,1,2}, {3,4,5}, {6,7,8}, // rows
        {0,3,6}, {1,4,7}, {2,5,8}, // cols
        {0,4,8}, {2,4,6}           // diagonals
    };

    // For each line, store the 3 positions
    vector<array<int,3>> line_pos;
    for (auto &v : lines) {
        line_pos.push_back({v[0], v[1], v[2]});
    }

    // For each position, which lines is it in?
    vector<vector<int>> pos_in_lines(9);
    for (int l = 0; l < 8; ++l) {
        for (int k = 0; k < 3; ++k) {
            pos_in_lines[line_pos[l][k]].push_back(l);
        }
    }

    // Count total permutations and valid ones
    long long total = 0, valid = 0;

    // Prepare array of indices 0..8
    vector<int> idx(9);
    for (int i = 0; i < 9; ++i) idx[i] = i;

    do {
        // For each line, store the first, second, third appearance time (index in permutation)
        // For each line, store the order in which its 3 positions appear
        // For each line, store the permutation index of its 3 positions
        bool disappointed = false;
        // For each line, get the order of appearance of its 3 positions
        for (int l = 0; l < 8; ++l) {
            array<int,3> pos = line_pos[l];
            // Find the index in permutation where each pos appears
            int ord[3];
            for (int k = 0; k < 3; ++k) {
                for (int t = 0; t < 9; ++t) {
                    if (idx[t] == pos[k]) {
                        ord[k] = t;
                        break;
                    }
                }
            }
            // Find the order: which comes first, second, third
            vector<pair<int,int>> v;
            for (int k = 0; k < 3; ++k) v.push_back({ord[k], k});
            sort(v.begin(), v.end());
            int first = v[0].second, second = v[1].second, third = v[2].second;
            // If first two have same number, last is different, disappointed
            if (c[pos[first]] == c[pos[second]] && c[pos[first]] != c[pos[third]]) {
                disappointed = true;
                break;
            }
        }
        if (!disappointed) ++valid;
        ++total;
    } while (next_permutation(idx.begin(), idx.end()));

    cout << fixed << setprecision(15) << (double)valid / total << endl;
    return 0;
}
