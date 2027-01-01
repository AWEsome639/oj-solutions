#include <bits/stdc++.h>
using namespace std;
int n; int firstc[16], lastc[16];
int memo[1<<16][16];
int f(int mask,int j){
    int &m=memo[mask][j];
    if(m>=0) return m;
    m=0;
    for(int i=0;i<n;i++) if(!(mask>>i&1)) if(firstc[i]==lastc[j]) if(!f(mask|1<<i,i)){ m=1; break; }
    return m;
}
int main(){
    if(scanf("%d",&n)!=1) return 0;
    char buf[64];
    for(int i=0;i<n;i++){ scanf("%s",buf); int len=(int)strlen(buf); firstc[i]=buf[0]-'a'; lastc[i]=buf[len-1]-'a'; }
    memset(memo,-1,sizeof(memo));
    bool win=false;
    for(int i=0;i<n;i++) if(!f(1<<i,i)){ win=true; break; }
    printf("%s\n", win?"First":"Second");
    return 0;
}
