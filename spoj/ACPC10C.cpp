#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    int caseNo = 1;
    while (getline(cin, line)) {
        string trimmed;
        for (char ch : line) if (!isspace((unsigned char)ch)) trimmed += ch;
        if (trimmed.empty()) continue;
        if (trimmed == "()") break;
        int depth = 0, maxLeafDepth = 0;
        for (char ch : line) {
            if (ch == '(') ++depth;
            else if (ch == ')') --depth;
            else if (ch == 'T' || ch == 'F') maxLeafDepth = max(maxLeafDepth, depth);
        }
        struct Frame { bool isAnd; bool val; int cnt; };
        vector<Frame> st;
        bool rootVal = false;
        for (char ch : line) {
            if (ch == '(') {
                int d = (int)st.size();
                bool isAnd = ((maxLeafDepth - d) % 2 == 1);
                st.push_back(Frame{isAnd, isAnd, 0});
            } else if (ch == 'T' || ch == 'F') {
                bool v = (ch == 'T');
                if (st.empty()) { rootVal = v; continue; }
                Frame &f = st.back();
                if (f.cnt == 0) f.val = v;
                else f.val = f.isAnd ? (f.val && v) : (f.val || v);
                f.cnt++;
            } else if (ch == ')') {
                if (st.empty()) continue;
                Frame f = st.back();
                st.pop_back();
                bool v = (f.cnt > 0) ? f.val : false;
                if (st.empty()) { rootVal = v; continue; }
                Frame &par = st.back();
                if (par.cnt == 0) par.val = v;
                else par.val = par.isAnd ? (par.val && v) : (par.val || v);
                par.cnt++;
            }
        }
        cout << caseNo++ << ". " << (rootVal ? "true" : "false") << "\n";
    }
    return 0;
}
