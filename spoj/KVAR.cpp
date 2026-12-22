#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while(T--) {
        int N;
        cin >> N;
        vector<int> A(N);
        for(int i=0;i<N;++i) cin >> A[i];
        // count local inversions
        int local = 0;
        for(int i=0;i+1<N;++i) {
            if(A[i]>A[i+1]) local++;
        }
        // count inversions
        int inv = 0;
        for(int i=0;i<N;++i) {
            for(int j=i+1;j<N;++j) {
                if(A[i]>A[j]) inv++;
            }
        }
        cout << (inv==local?"YES":"NO") << endl;
    }
    return 0;
}