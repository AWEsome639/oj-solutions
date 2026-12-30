#include <cstdio>
#include <string>
int main(){
    int t; if(scanf("%d",&t)!=1) return 0;
    for(int i=0;i<t;i++){
        long long k; if(scanf("%lld",&k)!=1) return 0;
        long long ans=k*100;
        for(long long m=1;m<=100;m++){
            std::string s=std::to_string(m*k);
            if(s.find("00")!=std::string::npos && s.size()>=2){ ans=m*k; break; }
        }
        printf("%lld\n",ans);
    }
    return 0;
}
