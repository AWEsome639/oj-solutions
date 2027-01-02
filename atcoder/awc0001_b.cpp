#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,L,R; if(scanf("%d %d %d",&N,&L,&R)!=3) return 0;
    int best=-1,bestP=-1;
    for(int i=1;i<=N;i++){ int p; scanf("%d",&p); if(p>=L&&p<=R){ if(p>bestP){ bestP=p; best=i; } } }
    printf("%d\n",best);
    return 0;
}
