#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Q;
    cin >> Q;
    // We maintain a multiset of "planting times" (cumulative days at which each plant was planted).
    // A plant planted at cumulative time s has current height = current_time - s.
    // For query type 3 H: harvest plants with height >= H, i.e. current_time - s >= H, i.e. s <= current_time - H.
    // So we need to count and remove all s <= current_time - H.
    multiset<long long> plants;
    long long current_time = 0;
    for (int i = 0; i < Q; i++) {
        int type;
        cin >> type;
        if (type == 1) {
            plants.insert(current_time);
        } else if (type == 2) {
            long long T;
            cin >> T;
            current_time += T;
        } else {
            long long H;
            cin >> H;
            long long threshold = current_time - H;
            // Count elements <= threshold
            auto it = plants.upper_bound(threshold);
            long long count = distance(plants.begin(), it);
            cout << count << "\n";
            plants.erase(plants.begin(), it);
        }
    }
    return 0;
}
