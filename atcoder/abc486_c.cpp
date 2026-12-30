#include <cstdio>
#include <string>
int main(){
    int n,k; if(scanf("%d %d",&n,&k)!=2) return 0;
    char buf[300005]; if(scanf("%300000s",buf)!=1) return 0;
    std::string s(buf);
    long long ans=0;
    for(int r=0;r<k;r++){
        int prevOn=0;
        for(int p=r;p<n;p+=k){
            if(s[p]=='o'){ if(!prevOn) ans++; prevOn=1; }
            else prevOn=0;
        }
    }
    printf("%lld\n",ans);
    return 0;
}
