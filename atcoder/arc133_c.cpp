#include <bits/stdc++.h>
using namespace std;
int main(){
    long long H,W,K;
    if(!(cin>>H>>W>>K)) return 0;
    vector<long long> A(H), B(W);
    long long sa=0, sb=0;
    for(int i=0;i<H;++i){ cin>>A[i]; sa=(sa+A[i]%K)%K; }
    for(int j=0;j<W;++j){ cin>>B[j]; sb=(sb+B[j]%K)%K; }
    if(sa!=sb){ cout << -1 << "\n"; return 0; }
    long long rowMaxFull = ((K-1)%K)*(W%K)%K;   // (K-1)*W mod K
    long long colMaxFull = ((K-1)%K)*(H%K)%K;   // (K-1)*H mod K
    long long sp=0, sq=0;
    for(int i=0;i<H;++i){ sp += ((rowMaxFull - A[i]%K) % K + K) % K; }
    for(int j=0;j<W;++j){ sq += ((colMaxFull - B[j]%K) % K + K) % K; }
    long long total = (K-1)*H*W;
    cout << total - max(sp,sq) << "\n";
    return 0;
}
