#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MOD = 20110520;

int n, m;
vector<vector<char>> a;

inline int pow3(int x){ int r=1; while(x--) r*=3; return r; }
// x-th ternary digit (1-based)
inline int digit(int s,int x){ for(int i=1;i<x;i++) s/=3; return s%3; }
// replace x-th digit with y
inline int setDigit(int s,int x,int y){
    int t=1; for(int i=1;i<x;i++) t*=3;
    int t2=t*3;
    return s/t2*t2 + s%t + y*t;
}

int main(){
    if(scanf("%d %d",&n,&m)!=2) return 0;
    vector<string> s(n);
    for(int i=0;i<n;i++){ char buf[128]; scanf("%s",buf); s[i]=buf; }
    // transpose so rows >= cols, keeping the contour width minimal
    if(n<m){
        vector<string> t(m, string(n,'_'));
        for(int i=0;i<n;i++)
            for(int j=0;j<m;j++)
                t[j][i]=s[i][j];
        s=t; swap(n,m);
    }
    a.assign(n+1, vector<char>(m+1,0));
    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++)
            a[i][j] = (s[i-1][j-1]=='_');

    int states=pow3(m);
    // f[side][j][state][k], k: side plug type 0 none, 1 unbent, 2 bent
    static ll f[2][11][60000][3];
    memset(f,0,sizeof(f));
    f[0][m][0][0]=1;

    for(int i=1;i<=n;i++){
        // first column j=1
        for(int p=0;p<states;p++){
            ll src=f[(i-1)&1][m][p][0];
            if(!src) continue;
            int d=digit(p,1);
            if(!a[i][1]){
                f[i&1][1][p][0]=(f[i&1][1][p][0]+src)%MOD;
            }else if(d==0){
                int p2=setDigit(p,1,2);
                f[i&1][1][p2][2]=(f[i&1][1][p2][2]+src)%MOD;
                p2=setDigit(p,1,1);
                f[i&1][1][p2][0]=(f[i&1][1][p2][0]+src)%MOD;
                f[i&1][1][p][1]=(f[i&1][1][p][1]+src)%MOD;
            }else if(d==1){
                int p2=setDigit(p,1,0);
                f[i&1][1][p2][2]=(f[i&1][1][p2][2]+src)%MOD;
                f[i&1][1][p][0]=(f[i&1][1][p][0]+src)%MOD;
            }else{
                int p2=setDigit(p,1,0);
                f[i&1][1][p2][0]=(f[i&1][1][p2][0]+src)%MOD;
                f[i&1][1][p][0]=(f[i&1][1][p][0]+src)%MOD;
            }
        }
        // other columns j=2..m
        for(int j=2;j<=m;j++){
            for(int p=0;p<states;p++){
                for(int k=0;k<3;k++){
                    ll src=f[i&1][j-1][p][k];
                    if(!src) continue;
                    int d=digit(p,j);
                    if(!a[i][j]){
                        if(k==0) f[i&1][j][p][0]=(f[i&1][j][p][0]+src)%MOD;
                        continue;
                    }
                    if(d==0){
                        int p2=setDigit(p,j,1);
                        if(k==0) f[i&1][j][p2][0]=(f[i&1][j][p2][0]+src)%MOD;
                        p2=setDigit(p,j,2);
                        if(k==1) f[i&1][j][p2][0]=(f[i&1][j][p2][0]+src)%MOD;
                        if(k==0) f[i&1][j][p2][2]=(f[i&1][j][p2][2]+src)%MOD;
                        if(k==2) f[i&1][j][p][0]=(f[i&1][j][p][0]+src)%MOD;
                        if(k==1||k==0) f[i&1][j][p][1]=(f[i&1][j][p][1]+src)%MOD;
                        if(k==2) f[i&1][j][p][2]=(f[i&1][j][p][2]+src)%MOD;
                    }else if(d==1){
                        int p2=setDigit(p,j,0);
                        if(k==1) f[i&1][j][p2][0]=(f[i&1][j][p2][0]+src)%MOD;
                        if(k==0) f[i&1][j][p2][2]=(f[i&1][j][p2][2]+src)%MOD;
                        if(k==0) f[i&1][j][p][0]=(f[i&1][j][p][0]+src)%MOD;
                    }else{
                        int p2=setDigit(p,j,0);
                        if(k==0) f[i&1][j][p2][0]=(f[i&1][j][p2][0]+src)%MOD;
                        if(k==0) f[i&1][j][p][0]=(f[i&1][j][p][0]+src)%MOD;
                    }
                }
            }
        }
        // clear previous row
        for(int j=1;j<=m;j++)
            for(int p=0;p<states;p++)
                for(int k=0;k<3;k++)
                    f[(i-1)&1][j][p][k]=0;
    }
    printf("%lld\n", f[n&1][m][0][0]%MOD);
    return 0;
}
