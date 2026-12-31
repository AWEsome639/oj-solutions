#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static const int LIM=1000000;
int main(){
    vector<char> comp(LIM+1,0);
    vector<int> pr;
    pr.reserve(80000);
    for(int i=2;i<=LIM;i++){
        if(!comp[i]){
            pr.push_back(i);
            if((long long)i*i<=LIM)
                for(long long j=(long long)i*i;j<=LIM;j+=i) comp[(size_t)j]=1;
        }
    }
    long long in;
    while(scanf("%lld",&in)==1){
        if(in<0) break;
        ull n=(ull)in;
        ull A=1,B=1;
        for(size_t k=0;k<pr.size();k++){
            int p=pr[k];
            if((ull)p*(ull)p>n) break;
            if(n%p==0){
                int e=0;
                while(n%p==0){ n/=p; e++; }
                for(int t=0;t<e/2;t++) A*=(ull)p;
                if(e&1) B*=(ull)p;
            }
        }
        if(n>1){
            ull s=(ull)(sqrtl((long double)n));
            while(s>0 && s*s>n) s--;
            while((s+1)*(s+1)<=n) s++;
            if(s*s==n) A*=s;
            else B*=n;
        }
        printf("%llu %llu\n",A,B);
    }
    return 0;
}
