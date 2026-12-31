#include <bits/stdc++.h>
using namespace std;
int N,C;
int T=200005;
vector<int> diff[31];
int main(){
    scanf("%d %d",&N,&C);
    for(int i=1;i<=C;i++) diff[i].assign(T+2,0);
    for(int i=0;i<N;i++){int s,t,c;scanf("%d %d %d",&s,&t,&c);
        diff[c][2*s-1]++; diff[c][2*t]--; }
    vector<int> cur(T+2,0);
    for(int i=1;i<=C;i++){ int run=0; for(int x=0;x<=T;x++){ run+=diff[i][x]; if(run>0) cur[x]++; } }
    int best=0; for(int x=0;x<=T;x++) best=max(best,cur[x]);
    printf("%d\n",best);
    return 0;
}
