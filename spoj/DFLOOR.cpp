#include <bits/stdc++.h>
using namespace std;
static const int MAXN=230;
int main(){
    int x,y;
    while(scanf("%d %d",&x,&y)==2){
        if(x==0&&y==0) break;
        vector<string> g(y);
        for(int i=0;i<y;i++){ char buf[32]; scanf("%s",buf); g[i]=buf; }
        int n=x*y;
        vector<bitset<MAXN>> rows(n);
        auto id=[&](int r,int c){ return r*x+c; };
        for(int r=0;r<y;r++) for(int c=0;c<x;c++){
            int eq=id(r,c);
            rows[eq].set(id(r,c));
            if(r>0) rows[eq].set(id(r-1,c));
            if(r+1<y) rows[eq].set(id(r+1,c));
            if(c>0) rows[eq].set(id(r,c-1));
            if(c+1<x) rows[eq].set(id(r,c+1));
            int rhs = 1 ^ (g[r][c]-'0');
            if(rhs) rows[eq].set(n);
        }
        vector<int> where(n,-1);
        int row=0;
        for(int col=0; col<n && row<n; col++){
            int sel=-1;
            for(int i=row;i<n;i++) if(rows[i][col]){ sel=i; break; }
            if(sel==-1) continue;
            swap(rows[sel], rows[row]);
            where[col]=row;
            for(int i=0;i<n;i++) if(i!=row && rows[i][col]) rows[i]^=rows[row];
            row++;
        }
        bool ok=true;
        for(int i=0;i<n;i++){
            bool any=false;
            for(int j=0;j<n;j++) if(rows[i][j]){ any=true; break; }
            if(!any && rows[i][n]){ ok=false; break; }
        }
        if(!ok){ printf("-1\n"); continue; }
        vector<int> sol(n,0);
        for(int col=0;col<n;col++) if(where[col]!=-1) sol[col] = rows[where[col]][n] ? 1 : 0;
        int cnt=0;
        for(int v: sol) cnt+=v;
        printf("%d\n", cnt);
        for(int r=0;r<y;r++) for(int c=0;c<x;c++) if(sol[id(r,c)]) printf("%d %d\n", c+1, r+1);
    }
    return 0;
}
