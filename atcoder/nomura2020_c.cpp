#include <bits/stdc++.h>
using namespace std;
typedef __int128 lll;
void pr(lll x){ if(x==0){ printf("0\n"); return; } string s; while(x>0){ s.push_back('0'+(int)(x%10)); x/=10; } reverse(s.begin(), s.end()); printf("%s\n", s.c_str()); }
int main(){
    int N; if(!(cin>>N)) return 0;
    vector<long long> A(N+1);
    for(int i=0;i<=N;i++) cin>>A[i];
    if(N==0){ if(A[0]==1) printf("1\n"); else printf("-1\n"); return 0; }
    vector<long long> MX(N+1,0);
    MX[N]=A[N];
    for(int d=N-1; d>=0; d--){
        long long cap = (long long)4e18;
        if(MX[d+1] > cap/2) MX[d]=cap;
        else MX[d] = A[d] + MX[d+1];
    }
    if(A[0] > 1 || MX[0] < 1){ printf("-1\n"); return 0; }
    vector<long long> v(N+1,0);
    v[0]=1;
    bool ok = (A[0] <= 1);
    for(int d=1; d<=N && ok; d++){
        long long internal = v[d-1] - A[d-1];
        if(internal < 0){ ok=false; break; }
        long long two = (internal > (long long)2e18) ? (long long)4e18 : internal*2;
        v[d] = min(two, MX[d]);
        if(v[d] < A[d]){ ok=false; break; }
    }
    if(!ok){ printf("-1\n"); return 0; }
    if(v[N] != A[N]){ printf("-1\n"); return 0; }
    lll tot=0; for(int d=0; d<=N; d++) tot += v[d];
    pr(tot);
    return 0;
}
