#include <bits/stdc++.h>
using namespace std;

// ASCII comment: CPCRC1D - Frequent Values

const int MAXN = 100005;
int n, q;
int a[MAXN];
int left_block[MAXN], right_block[MAXN], block_id[MAXN], block_len[MAXN];
int st[18][MAXN]; // Sparse table for RMQ on block lengths
int log2v[MAXN];

// Precompute log2 for sparse table
void compute_log2(int N) {
    log2v[1] = 0;
    for (int i = 2; i <= N; ++i)
        log2v[i] = log2v[i/2] + 1;
}

// Build sparse table for RMQ on block lengths
void build_sparse_table(int num_blocks) {
    for (int i = 0; i < num_blocks; ++i)
        st[0][i] = block_len[i];
    for (int k = 1; (1<<k) <= num_blocks; ++k) {
        for (int i = 0; i + (1<<k) <= num_blocks; ++i) {
            st[k][i] = max(st[k-1][i], st[k-1][i + (1<<(k-1))]);
        }
    }
}

// Query RMQ on block lengths in [l, r] (block indices)
int query_st(int l, int r) {
    if (l > r) return 0;
    int k = log2v[r - l + 1];
    return max(st[k][l], st[k][r - (1<<k) + 1]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    compute_log2(MAXN-1);

    while (cin >> n >> q) {
        if (n == 0 && q == 0) break;
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        // Run-length encode
        int num_blocks = 0;
        int l = 1;
        while (l <= n) {
            int r = l;
            while (r+1 <= n && a[r+1] == a[l]) ++r;
            for (int i = l; i <= r; ++i) {
                left_block[i] = l;
                right_block[i] = r;
                block_id[i] = num_blocks;
            }
            block_len[num_blocks] = r - l + 1;
            ++num_blocks;
            l = r + 1;
        }

        build_sparse_table(num_blocks);

        while (q--) {
            int i, j;
            cin >> i >> j;
            int ans = 0;
            // Left partial block
            int left_end = min(j, right_block[i]);
            ans = left_end - i + 1;
            // Right partial block
            int right_start = max(i, left_block[j]);
            ans = max(ans, j - right_start + 1);
            // Full blocks in between
            int left_block_idx = block_id[i] + 1;
            int right_block_idx = block_id[j] - 1;
            if (left_block_idx <= right_block_idx) {
                ans = max(ans, query_st(left_block_idx, right_block_idx));
            }
            cout << ans << '\n';
        }
    }
    return 0;
}
