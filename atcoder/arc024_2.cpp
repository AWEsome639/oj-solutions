#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<int> c(N);
    for(int i=0;i<N;i++) scanf("%d",&c[i]);
    bool allsame=true;
    for(int i=1;i<N;i++) if(c[i]!=c[0]) allsame=false;
    if(allsame){ printf("-1\n"); return 0; }
    // rotate to start of a run so runs are non-wrapping
    int st=0;
    while(st<N && c[st]==c[0]) st++;
    // build sequence starting at a color change
    vector<int> b;
    for(int i=0;i<N;i++) b.push_back(c[(st+i)%N]);
    int best=0, run=1;
    for(int i=1;i<N;i++){
        if(b[i]==b[i-1]) run++;
        else { best=max(best,run); run=1; }
    }
    best=max(best,run);
    printf("%d\n",(best+1)/2);
    return 0;
}
