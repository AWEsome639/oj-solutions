#include <bits/stdc++.h>
using namespace std;
struct Interval { long long s, e; int id; };
struct DSU {
    vector<int> p, r;
    DSU(int n) : p(n), r(n, 0) { for (int i = 0; i < n; i++) p[i] = i; }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    void unite(int a, int b) { a = find(a); b = find(b); if (a == b) return; if (r[a] < r[b]) swap(a, b); p[b] = a; if (r[a] == r[b]) r[a]++; }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n;
        cin >> n;
        vector<long long> S(n), E(n);
        vector<pair<long long,int> > events;
        events.reserve(2 * n);
        for (int i = 0; i < n; i++) {
            cin >> S[i] >> E[i];
            events.push_back(make_pair(S[i], i + 1));      // start: positive id+1
            events.push_back(make_pair(E[i], -(i + 1)));   // end: negative
        }
        // compute C max overlap via sweep: at same time ends before starts
        sort(events.begin(), events.end(), [](const pair<long long,int>& a, const pair<long long,int>& b) {
            if (a.first != b.first) return a.first < b.first;
            return a.second < b.second; // negative (ends) first
        });
        int activeCount = 0, C = 0;
        for (size_t i = 0; i < events.size(); i++) {
            if (events[i].second < 0) activeCount--;
            else { activeCount++; if (activeCount > C) C = activeCount; }
        }
        int answer;
        if (C <= 1) {
            answer = 2;
        } else if (!(E[0] <= S[1] || E[1] <= S[0])) {
            // professors 1 and 2 overlap -> automatically different rooms
            answer = C;
        } else {
            // sweep to find full cliques of size C and equality links when consecutive share C-1
            DSU dsu(n);
            set<pair<long long,int> > active; // (end, id)
            long long lastT = -1;
            bool havePrev = false;
            vector<int> pendingStarted, pendingEnded;
            // process grouped by time
            size_t i = 0;
            // We'll record snapshots after each event-time group
            while (i < events.size()) {
                long long tm = events[i].first;
                size_t j = i;
                while (j < events.size() && events[j].first == tm) j++;
                // process ends then starts within group
                for (size_t k = i; k < j; k++) if (events[k].second < 0) {
                    int id = -events[k].second - 1;
                    // it should be active with end==tm
                    active.erase(make_pair(E[id], id));
                    if (havePrev && S[id] <= lastT) pendingEnded.push_back(id);
                }
                for (size_t k = i; k < j; k++) if (events[k].second > 0) {
                    int id = events[k].second - 1;
                    active.insert(make_pair(E[id], id));
                    if (havePrev) pendingStarted.push_back(id);
                }
                if ((int)active.size() == C) {
                    if (havePrev) {
                        int newCount = 0, newId = -1;
                        for (size_t k = 0; k < pendingStarted.size(); k++) {
                            int id = pendingStarted[k];
                            if (E[id] > tm) { newCount++; newId = id; }
                        }
                        if (newCount == 1) {
                            // find leaving: ended since lastT and was active at lastT (start<=lastT)
                            int oldId = -1;
                            for (size_t k = 0; k < pendingEnded.size(); k++) {
                                int id = pendingEnded[k];
                                if (S[id] <= lastT) { oldId = id; break; }
                            }
                            if (oldId != -1) dsu.unite(oldId, newId);
                        }
                    }
                    lastT = tm;
                    havePrev = true;
                    pendingStarted.clear();
                    pendingEnded.clear();
                }
                i = j;
            }
            answer = (dsu.find(0) == dsu.find(1)) ? C + 1 : C;
        }
        cout << answer << "\n";
    }
    return 0;
}
