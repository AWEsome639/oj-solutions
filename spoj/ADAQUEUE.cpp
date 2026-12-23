#include <bits/stdc++.h>
using namespace std;
int main() {
    int Q;
    if (scanf("%d", &Q) != 1) return 0;
    deque<int> dq;
    bool rev = false;
    string out;
    char cmd[32];
    while (Q--) {
        scanf("%s", cmd);
        if (cmd[0] == 'r') {
            rev = !rev;
        } else if (cmd[0] == 'p') {
            int x;
            scanf("%d", &x);
            if (!rev) dq.push_back(x); else dq.push_front(x);
        } else if (cmd[0] == 't') {
            int x;
            scanf("%d", &x);
            if (!rev) dq.push_front(x); else dq.push_back(x);
        } else if (cmd[0] == 'f') {
            if (dq.empty()) out += "No job for Ada?\n";
            else {
                int x;
                if (!rev) { x = dq.front(); dq.pop_front(); }
                else { x = dq.back(); dq.pop_back(); }
                out += to_string(x);
                out.push_back('\n');
            }
        } else if (cmd[0] == 'b') {
            if (dq.empty()) out += "No job for Ada?\n";
            else {
                int x;
                if (!rev) { x = dq.back(); dq.pop_back(); }
                else { x = dq.front(); dq.pop_front(); }
                out += to_string(x);
                out.push_back('\n');
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
