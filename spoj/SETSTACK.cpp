#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        map<set<int>, int> id;
        vector<set<int>> sets;
        sets.push_back(set<int>()); // empty set id 0
        id[set<int>()] = 0;

        stack<int> stk;

        auto get_id = [&](const set<int>& s) -> int {
            auto it = id.find(s);
            if (it != id.end()) return it->second;
            int new_id = (int)sets.size();
            sets.push_back(s);
            id[s] = new_id;
            return new_id;
        };

        for (int i = 0; i < N; ++i) {
            string cmd;
            cin >> cmd;
            if (cmd == "PUSH") {
                stk.push(0);
            } else if (cmd == "DUP") {
                stk.push(stk.top());
            } else if (cmd == "UNION") {
                int a = stk.top(); stk.pop();
                int b = stk.top(); stk.pop();
                set<int> res;
                set_union(sets[a].begin(), sets[a].end(),
                          sets[b].begin(), sets[b].end(),
                          inserter(res, res.begin()));
                stk.push(get_id(res));
            } else if (cmd == "INTERSECT") {
                int a = stk.top(); stk.pop();
                int b = stk.top(); stk.pop();
                set<int> res;
                set_intersection(sets[a].begin(), sets[a].end(),
                                 sets[b].begin(), sets[b].end(),
                                 inserter(res, res.begin()));
                stk.push(get_id(res));
            } else if (cmd == "ADD") {
                int a = stk.top(); stk.pop(); // top
                int b = stk.top(); stk.pop(); // second
                set<int> res = sets[b];
                res.insert(a);
                stk.push(get_id(res));
            }
            cout << sets[stk.top()].size() << '\n';
        }
        cout << "***\n";
    }
    return 0;
}
