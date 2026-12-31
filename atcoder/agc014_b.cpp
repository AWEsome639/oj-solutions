#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<int> deg(N+1,0);
    for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);deg[a]^=1;deg[b]^=1;}
    for(int i=1;i<=N;i++) if(deg[i]){puts("NO");return 0;}
    puts("YES");return 0;
}
