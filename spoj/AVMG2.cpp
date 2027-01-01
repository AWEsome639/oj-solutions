#include <bits/stdc++.h>
using namespace std;

int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int m,n; scanf("%d %d",&m,&n);
        vector<string> g(m);
        for(int i=0;i<m;i++){ char buf[64]; scanf("%s",buf); g[i]=buf; }
        int sr=-1,sc=-1,tr=-1,tc=-1;
        for(int i=0;i<m;i++) for(int j=0;j<n;j++){
            if(g[i][j]=='T'){ sr=i; sc=j; }
            else if(g[i][j]=='W'){ tr=i; tc=j; }
        }
        // BFS from T over road cells
        vector<vector<int> > comp(m, vector<int>(n,-1));
        vector<int> ci, cj;
        deque<pair<int,int> > q;
        comp[sr][sc]=0; ci.push_back(sr); cj.push_back(sc); q.push_back(make_pair(sr,sc));
        const int dx[4]={-1,1,0,0}, dy[4]={0,0,-1,1};
        while(!q.empty()){
            pair<int,int> p=q.front(); q.pop_front();
            for(int d=0;d<4;d++){
                int x=p.first+dx[d], y=p.second+dy[d];
                if(x<0||x>=m||y<0||y>=n) continue;
                if(g[x][y]=='#') continue;
                if(comp[x][y]!=-1) continue;
                comp[x][y]=(int)ci.size();
                ci.push_back(x); cj.push_back(y); q.push_back(make_pair(x,y));
            }
        }
        if(comp[tr][tc]==-1){ printf("Mission Failed!\n"); continue; }
        int N=(int)ci.size();
        // unknown index per cell: all component cells except W
        vector<int> uid(N,-1);
        int U=0;
        for(int k=0;k<N;k++){ if(ci[k]==tr&&cj[k]==tc) continue; uid[k]=U++; }
        // build CSR for A (reduced Laplacian): diag deg(v), -1 per neighbour in unknowns
        vector<int> rowptr(U+1,0);
        vector<int> cols; cols.reserve(6*(size_t)U);
        vector<double> diag(U), rhs(U);
        vector<int> degOf(U);
        for(int k=0;k<N;k++){
            int i=uid[k]; if(i<0) continue;
            int deg=0;
            for(int d=0;d<4;d++){
                int x=ci[k]+dx[d], y=cj[k]+dy[d];
                if(x<0||x>=m||y<0||y>=n) continue;
                if(g[x][y]=='#') continue;
                deg++;
            }
            degOf[i]=deg;
            diag[i]=(double)deg;
            rhs[i]=(double)deg;
            for(int d=0;d<4;d++){
                int x=ci[k]+dx[d], y=cj[k]+dy[d];
                if(x<0||x>=m||y<0||y>=n) continue;
                if(g[x][y]=='#') continue;
                int u=uid[comp[x][y]];
                if(u<0) continue;   // neighbour is W -> value 0
                cols.push_back(u);
            }
            rowptr[i+1]=(int)cols.size();
        }
        // CSR already: row i occupies [rowptr[i], rowptr[i+1]) ; diag separate
        vector<double> x(U,0.0), r(U), z(U), p(U), Ap(U);
        // r = b - A x = b (x=0)
        r=rhs;
        double rz=0;
        for(int i=0;i<U;i++){ z[i]=r[i]/diag[i]; rz+=r[i]*z[i]; }
        p=z;
        double bz=rz;
        int it=0, maxit= 20000;
        double tol = 1e-20*bz;
        while(it<maxit && rz>tol){
            // Ap = A p
            for(int i=0;i<U;i++){
                double s=diag[i]*p[i];
                for(int e=rowptr[i]; e<rowptr[i+1]; ++e) s-=p[cols[e]];
                Ap[i]=s;
            }
            double pAp=0; for(int i=0;i<U;i++) pAp+=p[i]*Ap[i];
            if(!(pAp>0)) break;
            double alpha=rz/pAp;
            for(int i=0;i<U;i++){ x[i]+=alpha*p[i]; r[i]-=alpha*Ap[i]; }
            double rz2=0;
            for(int i=0;i<U;i++){ z[i]=r[i]/diag[i]; rz2+=r[i]*z[i]; }
            double beta=rz2/rz;
            for(int i=0;i<U;i++) p[i]=z[i]+beta*p[i];
            rz=rz2; it++;
        }
        printf("%.12f\n", x[uid[comp[sr][sc]]]);
    }
    return 0;
}
