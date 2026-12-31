#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    static char buf[200005];
    scanf("%s",buf);
    string S(buf);
    long long M=0; long long K=0;
    for(int i=0;i<N;i++){
        if(S[i]!='R') continue;
        if(i-1<0 || S[i-1]!='A') continue;
        if(i+1>=N || S[i+1]!='C') continue;
        long long a=0; int j=i-1;
        while(j>=0 && S[j]=='A'){ a++; j--; }
        long long c=0; j=i+1;
        while(j<N && S[j]=='C'){ c++; j++; }
        long long m=min(a,c);
        if(m>0){ M+=m; K++; }
    }
    long long ans=0;
    if(K>0){
        long long E=min(K, M/2);
        long long O=min(K, (M+1)/2);
        ans=max(2*E, 2*O-1);
    }
    printf("%lld\n",ans);
    return 0;
}
