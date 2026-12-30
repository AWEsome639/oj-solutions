#include <cstdio>
#include <string>
int main(){
    long long a,b; if(scanf("%lld %lld",&a,&b)!=2) return 0;
    std::string s=std::to_string(a)+std::to_string(b);
    long long v=0;
    for(char c: s) v=v*10+(c-'0');
    printf("%lld\n",v*2);
    return 0;
}
