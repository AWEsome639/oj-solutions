#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> neg, pos, zero;
    for (int i = 0; i < n; ++i) {
        int x; cin >> x;
        if (x < 0) neg.push_back(x);
        else if (x > 0) pos.push_back(x);
        else zero.push_back(x);
    }
    // Ensure group1 (neg): 1 negative
    vector<int> group1, group2, group3;
    group1.push_back(neg[0]);
    // pos must be nonempty, if not, take 2 negatives for group2 to make product positive
    if (!pos.empty()) {
        for (int i = 0; i < pos.size(); ++i) group2.push_back(pos[i]);
    } else {
        group2.push_back(neg[1]);
        group2.push_back(neg[2]);
    }
    // rest go to group3
    for (int i = 1; i < neg.size(); ++i) {
        if (pos.empty() && (i == 1 || i == 2)) continue; // already used
        group3.push_back(neg[i]);
    }
    for (int i = 0; i < zero.size(); ++i) group3.push_back(zero[i]);
    cout << group1.size();
    for (int v : group1) cout << " " << v;
    cout << "\n";
    cout << group2.size();
    for (int v : group2) cout << " " << v;
    cout << "\n";
    cout << group3.size();
    for (int v : group3) cout << " " << v;
    cout << endl;
    return 0;
}