#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    for(int tc=1;tc<=T;tc++){
        int n; scanf("%d",&n);
        int seen[105]={0}, child[105]={0}, st[105], top=0;
        for(int i=0;i<2*n;i++){
            int x; scanf("%d",&x);
            if(!seen[x]){
                seen[x]=1;
                if(top>0) child[st[top-1]]++;
                st[top++]=x;
            }else{
                top--;
            }
        }
        printf("Case %d:\n",tc);
        for(int i=1;i<=n;i++) printf("%d -> %d\n",i,child[i]);
        printf("\n");
    }
    return 0;
}
