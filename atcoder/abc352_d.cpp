#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, K;
    scanf("%d %d", &N, &K);
    
    vector<int> pos(N + 1);
    for (int i = 1; i <= N; i++) {
        int p;
        scanf("%d", &p);
        pos[p] = i;
    }
    
    if (K == 1) {
        printf("0\n");
        return 0;
    }
    
    multiset<int> s;
    for (int v = 1; v <= K; v++) {
        s.insert(pos[v]);
    }
    
    int ans = *s.rbegin() - *s.begin();
    
    for (int a = 2; a <= N - K + 1; a++) {
        s.erase(s.find(pos[a - 1]));
        s.insert(pos[a + K - 1]);
        ans = min(ans, *s.rbegin() - *s.begin());
    }
    
    printf("%d\n", ans);
    return 0;
}
