#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, Q;
    scanf("%d %d", &N, &Q);
    
    // next_uncalled: smallest ID not yet called
    int next_uncalled = 1;
    
    // Set of IDs that have been called but have not come yet
    set<int> waiting;
    
    for (int i = 0; i < Q; i++) {
        int t;
        scanf("%d", &t);
        if (t == 1) {
            // Call the smallest ID not yet called
            waiting.insert(next_uncalled);
            next_uncalled++;
        } else if (t == 2) {
            int x;
            scanf("%d", &x);
            // Person x comes to the teller
            waiting.erase(x);
        } else {
            // Call the smallest ID in waiting
            printf("%d\n", *waiting.begin());
        }
    }
    
    return 0;
}
