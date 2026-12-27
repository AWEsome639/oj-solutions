#include <bits/stdc++.h>
using namespace std;

// Parse the tree to find the maximum depth of any leaf ('0')
int get_max_depth(const string &s, int &pos, int depth) {
    if (s[pos] == '0') {
        ++pos;
        return depth;
    } else {
        ++pos;
        int left = get_max_depth(s, pos, depth + 1);
        int right = get_max_depth(s, pos, depth + 1);
        return max(left, right);
    }
}

// Find the number of cuts made before producing the first shortest piece
// (the first leaf at max depth)
bool find_first_shortest(const string &s, int &pos, int depth, int maxD, int &cuts, int &ans) {
    if (s[pos] == '0') {
        ++pos;
        return false;
    } else {
        ++cuts;
        ++pos;
        // If this cut is at depth maxD-1, its left child is at maxD and is the first shortest piece
        if (depth + 1 == maxD && ans == -1) {
            ans = cuts;
            // No need to continue, but must consume the tree
        }
        // Traverse left and right
        find_first_shortest(s, pos, depth + 1, maxD, cuts, ans);
        find_first_shortest(s, pos, depth + 1, maxD, cuts, ans);
        return false;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    while (cin >> n >> s) {
        int pos = 0;
        int maxD = get_max_depth(s, pos, 0);
        pos = 0;
        int cuts = 0, ans = -1;
        if (maxD == 0) ans = 0;
        else find_first_shortest(s, pos, 0, maxD, cuts, ans);
        cout << ans << '\n';
    }
    return 0;
}
