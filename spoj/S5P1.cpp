#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static const ull BASE=1000000000ULL;
static vector<ull> mul(const vector<ull>&A,const vector<ull>&B){
    size_t n=A.size(),m=B.size();vector<__uint128_t> t(n+m+1,0);
    for(size_t i=0;i<n;i++){if(!A[i])continue;for(size_t j=0;j<m;j++)t[i+j]+=(__uint128_t)A[i]*B[j];}
    for(size_t i=0;i+1<t.size();i++){t[i+1]+=t[i]/BASE;t[i]%=BASE;}
    vector<ull> C(t.size());for(size_t i=0;i<t.size();i++)C[i]=(ull)t[i];
    while(C.size()>1&&C.back()==0)C.pop_back();return C;
}
static string bigpow(ull a,ull e){vector<ull> r(1,1),b(1,a);while(e){if(e&1)r=mul(r,b);e>>=1;if(e)b=mul(b,b);}string s=to_string(r.back());char buf[16];for(int i=(int)r.size()-2;i>=0;i--){sprintf(buf,"%09llu",r[i]);s+=buf;}return s;}
int main(){
    int T;
    while(scanf("%d",&T)==1){
        while(T--){
            int n;scanf("%d",&n);
            vector<long long>a(n),b(n);
            for(int i=0;i<n;i++)scanf("%lld",&a[i]);
            char op[8];scanf("%s",op);
            for(int i=0;i<n;i++)scanf("%lld",&b[i]);
            bool lineErr=false;
            if(op[0]=='/'||op[0]=='%'){for(int i=0;i<n;i++)if(b[i]==0)lineErr=true;}
            if(lineErr){printf("Error\n");continue;}
            for(int i=0;i<n;i++){
                if(i)putchar(' ');
                if(op[0]=='+')printf("%lld",a[i]+b[i]);
                else if(op[0]=='-')printf("%lld",a[i]-b[i]);
                else if(op[0]=='*')printf("%lld",a[i]*b[i]);
                else if(op[0]=='/'){if(b[i]==0)printf("Error");else printf("%lld",a[i]/b[i]);}
                else if(op[0]=='%'){if(b[i]==0)printf("Error");else printf("%lld",a[i]%b[i]);}
                else fputs(bigpow((ull)a[i],(ull)b[i]).c_str(),stdout);
            }
            putchar('\n');
        }
    }
    return 0;
}
