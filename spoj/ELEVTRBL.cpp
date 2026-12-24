#include <bits/stdc++.h>
using namespace std;
int main() {
    int f, s, g, u, d;
    string out;
    while (scanf("%d %d %d %d %d", &f, &s, &g, &u, &d) == 5) {
        vector<int> dist(f + 1, -1);
        vector<int> q;
        q.reserve(f);
        dist[s] = 0;
        q.push_back(s);
        for (size_t qi = 0; qi < q.size() && dist[g] == -1; ++qi) {
            int v = q[qi];
            int up = v + u;
            if (up <= f && dist[up] == -1) { dist[up] = dist[v] + 1; q.push_back(up); }
            int dn = v - d;
            if (dn >= 1 && dist[dn] == -1) { dist[dn] = dist[v] + 1; q.push_back(dn); }
        }
        if (dist[g] == -1) out += "use the stairs\n";
        else { out += to_string(dist[g]); out.push_back('\n'); }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
