#include <bits/stdc++.h>
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    std::vector<int> p(N+1), pos(N+1);
    for(int i=1;i<=N;i++){ scanf("%d",&p[i]); pos[p[i]]=i; }
    std::vector<long long> a(N+1), b(N+1);
    for(int i=1;i<=N;i++){
        a[i] = 1LL*i*N;
        b[i] = 1LL*(N-i)*N + pos[i];
    }
    for(int i=1;i<=N;i++) printf("%lld%c", a[i], i==N?'\n':' ');
    for(int i=1;i<=N;i++) printf("%lld%c", b[i], i==N?'\n':' ');
    return 0;
}
