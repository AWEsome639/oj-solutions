#include <bits/stdc++.h>
using namespace std;

struct Line {
    long long a, b;
    int id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Line> lines(n);
    for (int i = 0; i < n; ++i) {
        cin >> lines[i].a >> lines[i].b;
        lines[i].id = i + 1;
    }

    // Sort by slope ascending, for equal slope keep only max b
    sort(lines.begin(), lines.end(), [](const Line& x, const Line& y) {
        if (x.a != y.a) return x.a < y.a;
        return x.b > y.b;
    });

    vector<Line> uniq;
    for (int i = 0; i < n; ++i) {
        if (i > 0 && lines[i].a == lines[i-1].a) {
            // same slope, keep only the one with largest b (already sorted)
            continue;
        }
        uniq.push_back(lines[i]);
    }

    vector<Line> st;
    for (const Line& l : uniq) {
        // pop while last two and new line make middle unnecessary
        while (st.size() >= 2) {
            Line l1 = st[st.size()-2];
            Line l2 = st[st.size()-1];
            // intersection(l1,l2) >= intersection(l2,l) ?
            // (b1-b2)*(a3-a2) >= (b2-b3)*(a2-a1)
            long long left = (l1.b - l2.b) * (l.a - l2.a);
            long long right = (l2.b - l.b) * (l2.a - l1.a);
            if (left >= right) {
                st.pop_back();
            } else {
                break;
            }
        }
        st.push_back(l);
    }

    // collect ids
    vector<int> ans;
    for (const Line& l : st) {
        ans.push_back(l.id);
    }
    sort(ans.begin(), ans.end());

    for (int id : ans) {
        cout << id << " ";
    }
    cout << "\n";

    return 0;
}
