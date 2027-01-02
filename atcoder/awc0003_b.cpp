#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<char> L(N+1),R(N+1);
    for(int i=1;i<=N;i++){ char a[4],b[4]; if(scanf("%1s %1s",a,b)!=2) return 0; L[i]=a[0]; R[i]=b[0]; }
    int cnt=0;
    for(int i=1;i<N;i++) if(R[i]==L[i+1]) cnt++;
    printf("%d\n",cnt);
    return 0;
}
