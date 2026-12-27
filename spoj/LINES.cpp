#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    while(scanf("%d",&N)==1 && N){
        vector<int> x(N), y(N);
        for(int i=0;i<N;i++) scanf("%d %d",&x[i],&y[i]);
        set<pair<int,int>> dirs;
        for(int i=0;i<N;i++){
            for(int j=i+1;j<N;j++){
                int dx=x[j]-x[i], dy=y[j]-y[i];
                int g=__gcd(abs(dx), abs(dy));
                dx/=g; dy/=g;
                if(dx<0 || (dx==0 && dy<0)){ dx=-dx; dy=-dy; }
                dirs.insert({dx,dy});
            }
        }
        printf("%d\n", (int)dirs.size());
    }
    return 0;
}
