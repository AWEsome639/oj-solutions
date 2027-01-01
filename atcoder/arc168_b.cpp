#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<long long> A(N);
    long long X=0;
    for(int i=0;i<N;i++){ scanf("%lld",&A[i]); X^=A[i]; }
    if(X!=0){ printf("-1\n"); return 0; }
    sort(A.begin(),A.end());
    long long V=-1;
    int i=0;
    while(i<N){ int j=i; while(j<N&&A[j]==A[i]) j++; if(((j-i)&1)&&A[i]>V) V=A[i]; i=j; }
    if(V<0) printf("0\n"); else printf("%lld\n",V-1);
    return 0;
}
