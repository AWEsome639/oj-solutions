#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    while (cin >> N && N != 0) {
        vector<long long> val(N);
        for (int i = 0; i < N; ++i) {
            cin >> val[i];
        }
        
        map<long long, int> sumToLeaf;
        int firstLeaf = (N - 1) / 2;
        for (int leaf = firstLeaf; leaf < N; ++leaf) {
            long long sum = 0;
            int node = leaf;
            while (node >= 0) {
                sum += val[node];
                if (node == 0) break;
                node = (node - 1) / 2;
            }
            if (sumToLeaf.find(sum) == sumToLeaf.end()) {
                sumToLeaf[sum] = leaf;
            }
        }
        
        int M;
        cin >> M;
        while (M--) {
            long long X;
            cin >> X;
            auto it = sumToLeaf.find(X);
            if (it != sumToLeaf.end()) {
                cout << it->second << "\n";
            } else {
                cout << "NOT FOUND\n";
            }
        }
    }
    
    return 0;
}
