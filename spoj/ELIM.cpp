#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    while (getline(cin, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
        while (!line.empty() && line.front() == ' ') line.erase(line.begin());
        if (line.empty()) continue;
        if (line == "0") break;
        vector<int> info1;
        {
            stringstream ss(line);
            int x;
            while (ss >> x) info1.push_back(x);
        }
        vector<int> info2;
        string line2;
        if (!getline(cin, line2)) break;
        {
            stringstream ss(line2);
            int x;
            while (ss >> x) info2.push_back(x);
        }
        vector<int> cur = info1;
        int ptr = 0;
        while ((int)cur.size() > 1) {
            int half = (int)cur.size() / 2;
            vector<int> nxt;
            nxt.reserve(half);
            for (int t = 0; t < half; t++) {
                int rank = info2[ptr++];
                nxt.push_back(cur[rank - 1]);
            }
            cur.swap(nxt);
        }
        cout << cur[0] << '\n';
    }
    return 0;
}
