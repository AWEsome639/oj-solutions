#include <bits/stdc++.h>
using namespace std;
int main(){
    int w,d;
    while(scanf("%d%d",&w,&d)==2){
        if(w==0&&d==0) break;
        int cf[21]={0},cs[21]={0},x;
        for(int i=0;i<w;i++){scanf("%d",&x);cf[x]++;}
        for(int i=0;i<d;i++){scanf("%d",&x);cs[x]++;}
        int ans=0;
        for(int v=1;v<=20;v++) ans += max(cf[v],cs[v])*v;
        printf("%d\n",ans);
    }
    return 0;
}
