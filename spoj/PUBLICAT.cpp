#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int C;
    if (!(cin >> C)) return 0;
    string line;

    for (int tc = 0; tc < C; ++tc) {
        int N;
        if (!(cin >> N)) break;
        getline(cin, line);   // drop the rest of the "N" line

        // Collect exactly N publication lines.
        vector<string> pubLines;
        if (!line.empty()) {
            bool hasToken = false;
            for (size_t i = 0; i < line.size(); ++i)
                if (line[i] != ' ' && line[i] != '\t' && line[i] != '\r') hasToken = true;
            if (hasToken) pubLines.push_back(line);
        }
        while ((int)pubLines.size() < N) {
            string s;
            if (!getline(cin, s)) break;
            bool blank = true;
            for (size_t i = 0; i < s.size(); ++i)
                if (s[i] != ' ' && s[i] != '\t' && s[i] != '\r') { blank = false; break; }
            if (blank) continue;
            pubLines.push_back(s);
        }

        map<string, int> id;
        vector<string> names;
        vector<vector<int> > pubs;

        for (int i = 0; i < (int)pubLines.size(); ++i) {
            istringstream iss(pubLines[i]);
            string w;
            vector<int> cur;
            while (iss >> w) {
                map<string, int>::iterator it = id.find(w);
                int v;
                if (it == id.end()) {
                    v = (int)names.size();
                    id[w] = v;
                    names.push_back(w);
                } else {
                    v = it->second;
                }
                cur.push_back(v);
            }
            if (!cur.empty()) pubs.push_back(cur);
        }

        int M = (int)names.size();
        vector<vector<int> > authorPubs(M);   // publications containing each author
        for (int i = 0; i < (int)pubs.size(); ++i)
            for (size_t j = 0; j < pubs[i].size(); ++j)
                authorPubs[pubs[i][j]].push_back(i);

        vector<int> dist(M, -1);
        map<string, int>::iterator oit = id.find(string("ORIZONDO"));
        if (oit != id.end()) {
            int src = oit->second;
            dist[src] = 0;
            vector<int> q;
            q.push_back(src);
            size_t head = 0;
            while (head < q.size()) {
                int u = q[head++];
                for (size_t k = 0; k < authorPubs[u].size(); ++k) {
                    int p = authorPubs[u][k];
                    for (size_t j = 0; j < pubs[p].size(); ++j) {
                        int v = pubs[p][j];
                        if (dist[v] == -1) {
                            dist[v] = dist[u] + 1;
                            q.push_back(v);
                        }
                    }
                }
            }
        }

        vector<string> sorted = names;
        sort(sorted.begin(), sorted.end());   // plain lexicographic order on uppercase strings

        string out;
        for (int i = 0; i < M; ++i) {
            int d = dist[id[sorted[i]]];
            if (i) out.push_back(' ');
            out += sorted[i];
            if (d >= 0) {
                out.push_back(' ');
                char buf[16];
                int len = 0;
                int x = d;
                if (x == 0) buf[len++] = '0';
                while (x > 0) { buf[len++] = (char)('0' + x % 10); x /= 10; }
                while (len > 0) out.push_back(buf[--len]);
            }
        }
        cout << out << "\n";
    }
    return 0;
}
