#include <cstdio>
#include <string>
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    int d=(n-1)/9+1, c=(n-1)%9+1;
    std::string s(d,(char)('0'+c));
    printf("%s\n",s.c_str());
    return 0;
}
