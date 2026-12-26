#include <bits/stdc++.h>
using namespace std;

// Find all 1-blocks in S, return vector of (l, r) pairs (0-based, inclusive)
vector<pair<int, int>> find_one_blocks(const string& S) {
    vector<pair<int, int>> blocks;
    int N = S.size();
    int i = 0;
    while (i < N) {
        if (S[i] == '1' && (i == 0 || S[i-1] == '0')) {
            int l = i;
            while (i < N && S[i] == '1') ++i;
            int r = i - 1;
            blocks.emplace_back(l, r);
        } else {
            ++i;
        }
    }
    return blocks;
}

int main() {
    int N, K;
    cin >> N >> K;
    string S;
    cin >> S;

    // Find all 1-blocks
    vector<pair<int, int>> blocks = find_one_blocks(S);

    // K-th 1-block: blocks[K-1], (K-1)-th 1-block: blocks[K-2]
    int l_prev = blocks[K-2].first, r_prev = blocks[K-2].second;
    int l_cur = blocks[K-1].first, r_cur = blocks[K-1].second;

    // Build answer
    string T;
    // 1. Copy S[0..r_prev]
    T += S.substr(0, r_prev+1);
    // 2. Add K-th 1-block (all '1's, length = r_cur-l_cur+1)
    T += string(r_cur - l_cur + 1, '1');
    // 3. Add zeros to fill up to r_cur (positions between after K-th 1-block and r_cur)
    int zeros = l_cur - r_prev - 1;
    if (zeros > 0) T += string(zeros, '0');
    // 4. Copy S[r_cur+1..N-1]
    if (r_cur+1 < N) T += S.substr(r_cur+1);

    cout << T << '\n';
    return 0;
}
