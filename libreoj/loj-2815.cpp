#include <bits/stdc++.h>
using namespace std;

struct Node {
    int ch;   // 0 = 'a', 1 = 'b'
    int num;  // length of this run
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    if (!(cin >> s >> t)) return 0;

    vector<Node> st[2];
    // Stack top (back) is the FIRST run of the string.
    // Runs alternate in character. Equal adjacent letters in the input are
    // never separated by an optimal solution, so we work on run lengths.
    for (int which = 0; which < 2; ++which) {
        const string &str = (which == 0 ? s : t);
        int n = (int)str.size();
        int i = n - 1;
        while (i >= 0) {
            int j = i;
            while (j > 0 && str[j - 1] == str[i]) --j;
            st[which].push_back({str[i] == 'b', i - j + 1});
            i = j - 1;
        }
    }

    vector<pair<int, int> > ans;

    auto popNode = [&](int w) {
        Node x = st[w].back();
        st[w].pop_back();
        return x;
    };
    // Prepend x to word w; its character matches the current first run,
    // so the two adjacent runs merge.
    auto insertNode = [&](int w, Node x) {
        if (!st[w].empty()) {
            x.num += st[w].back().num;
            st[w].pop_back();
        }
        st[w].push_back(x);
    };
    auto addAns = [&](int from, int to, int fromLen, int toLen) {
        // Output lengths are given for (original s, original t).
        if (from == 0) ans.push_back({fromLen, toLen});
        else ans.push_back({toLen, fromLen});
    };

    auto mergeSame = [&](int from, int to) {
        int k = (int)st[from].size();
        int m = (int)st[to].size();
        if (k > 4 && m == 1) {
            // Move the first three runs of the longer word to the front of
            // the shorter one (swap with an empty prefix).
            Node a = popNode(from), b = popNode(from), c = popNode(from);
            addAns(from, to, a.num + b.num + c.num, 0);
            insertNode(to, c);
            st[to].push_back(b);
            st[to].push_back(a);
        } else if (k > 3) {
            // Swap the first two runs of the longer word with the first run
            // of the shorter word (which starts with the same character).
            Node x = popNode(from), y = popNode(from), z = popNode(to);
            addAns(from, to, x.num + y.num, z.num);
            insertNode(from, z);
            insertNode(to, y);
            st[to].push_back(x);
        } else {
            // Move the first run of the longer word to the front of the
            // shorter word (it merges with its first run).
            Node x = popNode(from), y = popNode(to);
            addAns(from, to, x.num, 0);
            y.num += x.num;
            st[to].push_back(y);
        }
    };

    auto exchangeDiff = [&](int from, int to) {
        if ((int)st[from].size() > 4) {
            // Swap the first three runs of the longer word with the first
            // run of the shorter word, balancing the run counts.
            Node a = popNode(from), b = popNode(from), c = popNode(from);
            Node d = popNode(to);
            addAns(from, to, a.num + b.num + c.num, d.num);
            insertNode(from, d);
            insertNode(to, c);
            st[to].push_back(b);
            st[to].push_back(a);
        } else {
            // Typical move: swap the first runs (their characters differ).
            Node x = popNode(from), y = popNode(to);
            addAns(from, to, x.num, y.num);
            insertNode(from, y);
            insertNode(to, x);
        }
    };

    while (st[0].size() > 1 || st[1].size() > 1) {
        if (st[0].back().ch == st[1].back().ch) {
            if (st[0].size() >= st[1].size()) mergeSame(0, 1);
            else mergeSame(1, 0);
        } else {
            if (st[0].size() >= st[1].size()) exchangeDiff(0, 1);
            else exchangeDiff(1, 0);
        }
    }

    cout << ans.size() << '\n';
    for (auto &op : ans) cout << op.first << ' ' << op.second << '\n';
    return 0;
}
