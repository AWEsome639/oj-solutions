#include <bits/stdc++.h>
using namespace std;

// Check if the traversals can be of the same binary tree
// l1, r1: pre-order range
// l2, r2: post-order range
// l3, r3: in-order range
// Returns true if possible, false otherwise
bool check(
    const vector<int>& pre, const vector<int>& post, const vector<int>& in,
    const vector<int>& in_pos, const vector<int>& post_pos,
    int l1, int r1, int l2, int r2, int l3, int r3
) {
    // Empty subtree
    if (r1 - l1 == 0) return true;
    // Size mismatch
    if ((r1 - l1) != (r2 - l2) || (r1 - l1) != (r3 - l3)) return false;
    // Single node
    if (r1 - l1 == 1) {
        int v1 = pre[l1], v2 = post[l2], v3 = in[l3];
        return v1 == v2 && v2 == v3;
    }
    // Root must match
    int root = pre[l1];
    if (post[r2-1] != root || in_pos[root] < l3 || in_pos[root] >= r3) return false;
    int in_root = in_pos[root];
    int left_size = in_root - l3;
    int right_size = r3 - (in_root + 1);

    // If left_size > 0, left child exists
    if (left_size > 0) {
        int left_root = pre[l1+1];
        // The left subtree in post-order ends at l2+left_size-1
        if (post_pos[left_root] < l2 || post_pos[left_root] >= l2+left_size) return false;
        if (!check(pre, post, in, in_pos, post_pos,
                   l1+1, l1+1+left_size,
                   l2, l2+left_size,
                   l3, in_root))
            return false;
    }
    // If right_size > 0, right child exists
    if (right_size > 0) {
        int right_root = pre[l1+1+left_size];
        // The right subtree in post-order ends at r2-2 (before root)
        if (post_pos[right_root] < l2+left_size || post_pos[right_root] >= r2-1) return false;
        if (!check(pre, post, in, in_pos, post_pos,
                   l1+1+left_size, r1,
                   l2+left_size, r2-1,
                   in_root+1, r3))
            return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<int> pre(N), post(N), in(N);
    for (int i = 0; i < N; ++i) cin >> pre[i];
    for (int i = 0; i < N; ++i) cin >> post[i];
    for (int i = 0; i < N; ++i) cin >> in[i];

    // Map node value to its index in in-order and post-order
    vector<int> in_pos(N+1), post_pos(N+1);
    for (int i = 0; i < N; ++i) in_pos[in[i]] = i;
    for (int i = 0; i < N; ++i) post_pos[post[i]] = i;

    bool ok = check(pre, post, in, in_pos, post_pos, 0, N, 0, N, 0, N);
    cout << (ok ? "yes" : "no") << '\n';
    return 0;
}
