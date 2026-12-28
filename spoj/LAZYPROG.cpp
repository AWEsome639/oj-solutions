#include <bits/stdc++.h>
using namespace std;

struct Job {
    int a;
    double rem;
    bool operator<(const Job& other) const {
        return a < other.a; // max-heap by a
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    cout << fixed << setprecision(2);
    while (t--) {
        int n;
        cin >> n;
        vector<tuple<int, int, long long>> contracts(n);
        for (int i = 0; i < n; ++i) {
            int a, b;
            long long d;
            cin >> a >> b >> d;
            contracts[i] = make_tuple(a, b, d);
        }
        sort(contracts.begin(), contracts.end(),
             [](const tuple<int,int,long long>& x, const tuple<int,int,long long>& y) {
                 return get<2>(x) < get<2>(y);
             });
        priority_queue<Job> pq;
        double total_time = 0.0;
        double cost = 0.0;
        for (auto& c : contracts) {
            int a = get<0>(c);
            int b = get<1>(c);
            long long d = get<2>(c);
            total_time += b;
            pq.push({a, (double)b});
            while (total_time > (double)d) {
                if (pq.empty()) break;
                Job cur = pq.top();
                pq.pop();
                double need = total_time - (double)d;
                double reduce = min(cur.rem, need);
                cost += reduce / (double)cur.a;
                total_time -= reduce;
                cur.rem -= reduce;
                if (cur.rem > 1e-9) {
                    pq.push(cur);
                }
            }
        }
        cout << cost << "\n";
    }
    return 0;
}
