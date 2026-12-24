#include <bits/stdc++.h>
using namespace std;
static int toMin(const string &t) {
    int h = (t[0] - '0') * 10 + (t[1] - '0');
    int m = (t[3] - '0') * 10 + (t[4] - '0');
    return h * 60 + m;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    string dummy;
    getline(cin, dummy);
    string out;
    while (T--) {
        int N;
        cin >> N;
        getline(cin, dummy);
        vector<pair<int, string>> shows;
        shows.reserve(N);
        for (int i = 0; i < N; ++i) {
            string line;
            getline(cin, line);
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) { --i; continue; }
            size_t p1 = line.find(' ');
            string sh = line.substr(0, p1);
            size_t p2 = line.find(' ', p1 + 1);
            while (p2 != string::npos && p2 == p1 + 1) { p1 = p2; p2 = line.find(' ', p1 + 1); }
            // robust tokenization using stringstream
            stringstream ss(line);
            string st, en, name;
            ss >> st >> en;
            getline(ss, name);
            size_t pos = 0;
            while (pos < name.size() && name[pos] == ' ') ++pos;
            name = name.substr(pos);
            while (!name.empty() && (name.back() == '\r' || name.back() == ' ')) name.pop_back();
            shows.push_back({toMin(st), name});
        }
        sort(shows.begin(), shows.end(), [](const pair<int,string>&a, const pair<int,string>&b){ return a.first < b.first; });
        vector<int> starts(N);
        for (int i = 0; i < N; ++i) starts[i] = shows[i].first;
        int Q;
        cin >> Q;
        while (Q--) {
            string qt;
            cin >> qt;
            int qm = toMin(qt);
            int idx = (int)(upper_bound(starts.begin(), starts.end(), qm) - starts.begin()) - 1;
            if (idx < 0) idx = N - 1;
            int nxt = (idx + 1) % N;
            out += shows[nxt].second;
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
