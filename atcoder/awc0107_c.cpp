#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, Q; cin >> N >> Q;
    vector<string> name(N);
    vector<long long> V(N);
    map<long long, vector<int>> byPrice;
    for (int i=0;i<N;i++){ cin >> name[i] >> V[i]; byPrice[V[i]].push_back(i); }
    vector<long long> prices;
    for (auto &kv : byPrice) prices.push_back(kv.first);
    for (int q=0;q<Q;q++){
        long long X; cin >> X;
        auto it = byPrice.find(X);
        if (it != byPrice.end()){
            string out;
            for (size_t k=0;k<it->second.size();k++){
                if (k) out += " ";
                out += name[it->second[k]];
            }
            cout << out << "\n";
        } else {
            auto pit = lower_bound(prices.begin(), prices.end(), X);
            long long bestDiff = LLONG_MAX; int bestIdx = -1;
            if (pit != prices.end()){
                long long d = *pit - X;
                int idx = byPrice[*pit].front();
                if (d < bestDiff || (d == bestDiff && idx < bestIdx)){ bestDiff = d; bestIdx = idx; }
            }
            if (pit != prices.begin()){
                auto q2 = prev(pit);
                long long d = X - *q2;
                int idx = byPrice[*q2].front();
                if (d < bestDiff || (d == bestDiff && idx < bestIdx)){ bestDiff = d; bestIdx = idx; }
            }
            cout << name[bestIdx] << "\n";
        }
    }
    return 0;
}
