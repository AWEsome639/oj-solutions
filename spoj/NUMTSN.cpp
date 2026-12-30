#include <cstdio>
#include <cstring>
#include <string>
using namespace std;
const int MOD=1000000007;
const int OFF=56, SZ=114, PMAX=56;
static int g[PMAX][SZ][SZ];
static int pw7[60];
static int led[10];
void init(){
    for(int i=0;i<SZ;i++) for(int j=0;j<SZ;j++) g[0][i][j]=0;
    g[0][OFF][OFF]=1;
    for(int p=1;p<PMAX;p++){
        for(int i=1;i<=2*OFF;i++){
            for(int j=1;j<=2*OFF;j++){
                long long cur=g[p-1][i][j];
                if(!cur) continue;
                long long v;
                v=(v=cur)+g[p][i+1][j]; g[p][i+1][j]=(int)(v%MOD);
                v=(v=cur)+g[p][i-1][j+1]; g[p][i-1][j+1]=(int)(v%MOD);
                v=(v=cur)+g[p][i][j-1]; g[p][i][j-1]=(int)(v%MOD);
                v=(long long)cur*7+g[p][i][j]; g[p][i][j]=(int)(v%MOD);
            }
        }
    }
    pw7[0]=1; for(int i=1;i<60;i++) pw7[i]=(int)((long long)pw7[i-1]*7%MOD);
    led[0]=led[1]=led[2]=led[4]=led[5]=led[7]=led[8]=1;
}
long long cnt369(const string&s){
    int L=s.size(); long long ans=0; int d1=0,d2=0;
    for(int i=0;i<L;i++){
        int lim=s[i]-'0';
        for(int d=0;d<lim;d++){
            int n1=d1,n2=d2;
            if(d==3) n1++; else if(d==6){n1--;n2++;} else if(d==9) n2--;
            int p=L-1-i;
            int a=OFF-n1, b=OFF-n2;
            if(a>=0&&a<SZ&&b>=0&&b<SZ) ans+=g[p][a][b];
        }
        ans%=MOD;
        int d=lim;
        if(d==3) d1++; else if(d==6){d1--;d2++;} else if(d==9) d2--;
    }
    if(d1==0&&d2==0) ans=(ans+1)%MOD;
    return ans%MOD;
}
long long cntNo(const string&s){
    int L=s.size(); long long ans=0; bool ok=true;
    for(int i=0;i<L;i++){
        int lim=s[i]-'0'; int rem=L-1-i;
        int smaller=0;
        for(int d=0;d<lim;d++) if(led[d]) smaller++;
        ans=(ans+(long long)smaller*pw7[rem])%MOD;
        if(!led[lim]){ ok=false; break; }
    }
    if(ok) ans=(ans+1)%MOD;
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
    init();
    int T; if(scanf("%d",&T)!=1) return 0;
    char A[80],B[80];
    while(T--){
        scanf("%s %s",A,B);
        string a(A), b(B);
        long long x=(cnt369(b)-cnt369(dec1(a)))%MOD;
        long long y=(cntNo(b)-cntNo(dec1(a)))%MOD;
        long long r=((x-y)%MOD+MOD)%MOD;
        printf("%lld\n",r);
    }
    return 0;
}
