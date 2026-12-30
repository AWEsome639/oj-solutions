#include <cstdio>
#include <string>
int main(){
    char buf[128]; if(scanf("%127s",buf)!=1) return 0;
    std::string s(buf); int c[6]={0,0,0,0,0,0};
    for(char ch: s) if(ch>='A'&&ch<='F') c[ch-'A']++;
    for(int i=0;i<6;i++) printf("%d%s",c[i],(i==5)?"\n":" ");
    return 0;
}
