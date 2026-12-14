#include <bits/stdc++.h>
using namespace std;
int n,m,N;
int nbr[25];
int pc(int x){int r=0;while(x){r+=x&1;x>>=1;}return r;}
int step(int cur){
    int nxt=0;
    for(int i=0;i<N;i++){
        int c=pc(cur&nbr[i]);
        bool alive=(cur>>i)&1;
        if(c==3 || (alive&&c==2)) nxt|=1<<i;
    }
    return nxt;
}
int main(){
    int T; scanf("%d",&T);
    while(T--){
        scanf("%d %d",&n,&m); N=n*m;
        for(int i=0;i<N;i++) nbr[i]=0;
        for(int r=0;r<n;r++) for(int c=0;c<m;c++){
            int i=r*m+c;
            for(int dr=-1;dr<=1;dr++) for(int dc=-1;dc<=1;dc++){
                if(!dr&&!dc) continue;
                int rr=r+dr,cc=c+dc;
                if(rr>=0&&rr<n&&cc>=0&&cc<m) nbr[i]|=1<<(rr*m+cc);
            }
        }
        long long ans=0;
        for(int mask=0;mask<(1<<N);mask++){
            int cur=mask;
            unordered_set<int> seen;
            bool extinct=false;
            while(true){
                if(cur==0){extinct=true;break;}
                if(seen.count(cur)) break;
                seen.insert(cur);
                cur=step(cur);
            }
            if(!extinct) ans++;
        }
        printf("%lld\n",ans);
    }
    return 0;
}
// Time: O(2^(nm) * nm * steps), Memory: O(2^(nm))
