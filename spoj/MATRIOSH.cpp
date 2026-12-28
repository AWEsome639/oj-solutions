#include <bits/stdc++.h>
using namespace std;

struct Frame {
    long long size;
    long long directSum;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        vector<Frame> st;
        bool valid = true;
        long long x;
        bool any = false;
        while (ss >> x) {
            any = true;
            if (x < 0) {
                st.push_back({-x, 0});
            } else {
                if (st.empty() || st.back().size != x) {
                    valid = false;
                    break;
                }
                if (st.back().directSum >= x) {
                    valid = false;
                    break;
                }
                long long sz = st.back().size;
                st.pop_back();
                if (!st.empty()) {
                    st.back().directSum += sz;
                }
            }
        }
        if (!any) continue;
        if (valid && !st.empty()) valid = false;
        if (valid) {
            cout << ":-) Matrioshka!\n";
        } else {
            cout << ":-( Try again.\n";
        }
    }
    return 0;
}
