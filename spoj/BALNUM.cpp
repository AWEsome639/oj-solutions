#include <cstdio>
#include <cstring>
#include <string>
using namespace std;
static long long memo[21][59049][2];
static int have[21][59049][2];
static int pw3[12];
static int sOdd[59049], sEven[59049];
static int balancedSt(int st){
    int t=st;
    for(int d=0;d<10;d++){
        int v=t%3; t/=3;
        if(d%2==1){ if(v==2) return 0; }
        else { if(v==1) return 0; }
    }
    return 1;
}
long long F(int len,int st,int started){
    if(len==0) return (started && balancedSt(st))?1:0;
    if(have[len][st][started]) return memo[len][st][started];
    long long s=0;
    for(int d=0;d<10;d++){
        if(!started && d==0) s+=F(len-1,st,0);
        else{
            int v=(st/pw3[d])%3; int nv = (v==0)?2:(v==2?1:2);
            s+=F(len-1, st + (nv-v)*pw3[d], 1);
        }
    }
    have[len][st][started]=1; memo[len][st][started]=s;
    return s;
}
long long countUpTo(const string&s){
    int L=s.size(); long long ans=0; int st=0; bool started=false;
    for(int i=0;i<L;i++){
        int lim=s[i]-'0';
        for(int d=0;d<lim;d++){
            if(!started && d==0) ans+=F(L-1-i,st,0);
            else{
                int v=(st/pw3[d])%3; int nv=(v==0)?2:(v==2?1:2);
                ans+=F(L-1-i, st+(nv-v)*pw3[d], 1);
            }
        }
        if(!started && lim==0) continue;
        int v=(st/pw3[lim])%3; int nv=(v==0)?2:(v==2?1:2);
        st += (nv-v)*pw3[lim]; started=true;
    }
    if(started && balancedSt(st)) ans++;
    return ans;
}
string dec1(string s){
    int i=s.size()-1;
    while(i>=0 && s[i]=='0'){ s[i]='9'; i--; }
    if(i<0) return "0";
    s[i]--;
    int p=0; while(p<(int)s.size()-1 && s[p]=='0') p++;
    return s.substr(p);
}
int main(){
    pw3[0]=1; for(int i=1;i<=11;i++) pw3[i]=pw3[i-1]*3;
    int T; if(scanf("%d",&T)!=1) return 0;
    char A[40],B[40];
    while(T--){
        scanf("%s %s",A,B);
        printf("%lld\n", countUpTo(string(B))-countUpTo(dec1(string(A))));
    }
    return 0;
}
