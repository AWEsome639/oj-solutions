#include <bits/stdc++.h>
using namespace std;

int main(){
    int N;
    if(scanf("%d", &N) != 1) return 0;
    vector<string> S(N);
    char buf[305];
    for(int i = 0; i < N; ++i){ scanf("%s", buf); S[i] = buf; }
    long long ans = 0;
    for(int q = 0; q < N; ++q){
        bool ok = true;
        for(int i = 0; i < N && ok; ++i){
            for(int j = 0; j < N; ++j){
                int r = (j + q) % N;
                int c = ((i - q) % N + N) % N;
                if(S[i][j] != S[r][c]){ ok = false; break; }
            }
        }
        if(ok) ans += N;
    }
    printf("%lld\n", ans);
    return 0;
}
