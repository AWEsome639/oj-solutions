#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    for(int tc=1;tc<=T;tc++){
        int N,R;
        scanf("%d %d",&N,&R);
        vector<char> out(N+1,0), in(N+1,0);
        for(int i=0;i<R;i++){
            int a,b; scanf("%d %d",&a,&b);
            if(a>=0&&a<=N) out[a]=1;
            if(b>=0&&b<=N) in[b]=1;
        }
        bool bad=false;
        for(int i=0;i<=N;i++) if(out[i]&&in[i]){ bad=true; break; }
        printf("Scenario #%d: %s\n", tc, bad?"spied":"spying");
    }
    return 0;
}
