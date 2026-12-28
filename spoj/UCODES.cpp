#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m;
    int caseNo = 0;
    while (cin >> m && m != 0) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        vector<string> codes(m);
        for (int i = 0; i < m; ++i) {
            string line;
            getline(cin, line);
            // trim whitespace
            size_t start = line.find_first_not_of(" \t\r\n");
            size_t end = line.find_last_not_of(" \t\r\n");
            if (start == string::npos) codes[i] = "";
            else codes[i] = line.substr(start, end - start + 1);
        }
        ++caseNo;
        // priority queue: (L, P, r)
        priority_queue<tuple<int, string, string>, vector<tuple<int, string, string>>, greater<tuple<int, string, string>>> pq;
        map<string, pair<int, string>> dist; // residual -> (L, P)
        // global best
        pair<int, string> best = {INT_MAX, ""};
        // initial seeds
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < m; ++j) {
                if (i == j) continue;
                string a = codes[i], b = codes[j];
                if (a.size() < b.size() && b.compare(0, a.size(), a) == 0) {
                    string r = b.substr(a.size());
                    int L = (int)b.size();
                    string P = b;
                    auto it = dist.find(r);
                    if (it == dist.end() || make_pair(L, P) < it->second) {
                        dist[r] = {L, P};
                        pq.emplace(L, P, r);
                    }
                }
            }
        }
        // duplicate codewords
        for (int i = 0; i < m; ++i) {
            for (int j = i + 1; j < m; ++j) {
                if (codes[i] == codes[j]) {
                    string w = codes[i];
                    int L = (int)w.size();
                    string P = w;
                    if (make_pair(L, P) < best) best = {L, P};
                }
            }
        }
        // Dijkstra
        while (!pq.empty()) {
            auto [L, P, r] = pq.top();
            pq.pop();
            auto it = dist.find(r);
            if (it == dist.end() || it->second != make_pair(L, P)) continue;
            if (make_pair(L, P) >= best) break; // all further >= best
            for (const string& w : codes) {
                if (w == r) {
                    // candidate final
                    if (make_pair(L, P) < best) best = {L, P};
                } else if (w.size() < r.size() && r.compare(0, w.size(), w) == 0) {
                    string s = r.substr(w.size());
                    auto it2 = dist.find(s);
                    if (it2 == dist.end() || make_pair(L, P) < it2->second) {
                        dist[s] = {L, P};
                        pq.emplace(L, P, s);
                    }
                } else if (r.size() < w.size() && w.compare(0, r.size(), r) == 0) {
                    string s = w.substr(r.size());
                    int newL = L + (int)s.size();
                    string newP = P + s;
                    auto it2 = dist.find(s);
                    if (it2 == dist.end() || make_pair(newL, newP) < it2->second) {
                        dist[s] = {newL, newP};
                        pq.emplace(newL, newP, s);
                    }
                }
            }
        }
        cout << "Code " << caseNo << ": " << best.first << " bits\n";
        for (size_t i = 0; i < best.second.size(); i += 20) {
            cout << best.second.substr(i, 20) << "\n";
        }
        cout << "\n";
    }
    return 0;
}
