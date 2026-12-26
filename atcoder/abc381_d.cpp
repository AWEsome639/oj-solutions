#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    scanf("%d", &N);
    vector<int> A(N);
    for (int i = 0; i < N; i++) scanf("%d", &A[i]);
    
    int ans = 0;
    
    for (int parity = 0; parity < 2; parity++) {
        // Build pair array for positions with given parity
        vector<int> B, V;
        for (int i = parity; i + 1 < N; i += 2) {
            B.push_back(A[i]);
            V.push_back(A[i] == A[i+1] ? 1 : 0);
        }
        
        int m = B.size();
        unordered_map<int, int> lastPos;
        int left = 0;
        
        for (int right = 0; right < m; right++) {
            if (!V[right]) {
                // Reset window
                lastPos.clear();
                left = right + 1;
                continue;
            }
            
            if (lastPos.count(B[right]) && lastPos[B[right]] >= left) {
                left = lastPos[B[right]] + 1;
            }
            lastPos[B[right]] = right;
            
            int windowLen = right - left + 1;
            ans = max(ans, 2 * windowLen);
        }
    }
    
    printf("%d\n", ans);
    return 0;
}
