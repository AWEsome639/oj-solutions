#include <bits/stdc++.h>
using namespace std;
const int MOD=998244353;

struct FastIn {
    char buf[1<<20]; int len=0,pos=0;
    int gc(){ if(pos==len){len=fread(buf,1,sizeof(buf),stdin);pos=0;if(!len)return -1;} return buf[pos++]; }
    long long read(){
        int c=gc(); while(c!='-'&&(c<'0'||c>'9')) c=gc();
        bool neg=false; if(c=='-'){neg=true;c=gc();}
        long long x=0; while(c>='0'&&c<='9'){x=x*10+c-'0';c=gc();}
        return neg?-x:x;
    }
};

int main(){
    FastIn in;
    int T=(int)in.read();
    mt19937 rng(123456789);
    while(T--){
        int n=(int)in.read();
        vector<vector<int>> A(n,vector<int>(n)), B=A, C=A;
        for(int i=0;i<n;i++) for(int j=0;j<n;j++) A[i][j]=(int)in.read();
        for(int i=0;i<n;i++) for(int j=0;j<n;j++) B[i][j]=(int)in.read();
        for(int i=0;i<n;i++) for(int j=0;j<n;j++) C[i][j]=(int)in.read();
        bool ok=true;
        for(int round=0;round<2 && ok;round++){
            vector<long long> r(n);
            for(int k=0;k<n;k++) r[k]=rng()%MOD;
            vector<long long> Br(n,0);
            for(int i=0;i<n;i++){
                long long s=0;
                for(int k=0;k<n;k++) s=(s+(long long)B[i][k]*r[k])%MOD;
                Br[i]=s;
            }
            vector<long long> AB(n,0);
            for(int i=0;i<n;i++){
                long long s=0;
                for(int k=0;k<n;k++) s=(s+(long long)A[i][k]*Br[k])%MOD;
                AB[i]=s;
            }
            for(int i=0;i<n;i++){
                long long s=0;
                for(int k=0;k<n;k++) s=(s+(long long)C[i][k]*r[k])%MOD;
                if(AB[i]!=s){ok=false;break;}
            }
        }
        printf(ok?"Yes\n":"No\n");
    }
    return 0;
}
// Time: O(T n^2), Memory: O(n^2)
