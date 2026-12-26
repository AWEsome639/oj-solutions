#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,B;
    while(scanf("%d %d",&N,&B)==2){
        if(N==0&&B==0) break;
        vector<int> b(B);
        for(int i=0;i<B;i++) scanf("%d",&b[i]);
        vector<char> can(N+1,0);
        for(int i=0;i<B;i++) for(int j=0;j<B;j++){
            int d=abs(b[i]-b[j]);
            if(d<=N) can[d]=1;
        }
        bool ok=true;
        for(int d=0;d<=N;d++) if(!can[d]){ ok=false; break; }
        printf("%c\n", ok?'Y':'N');
    }
    return 0;
}
