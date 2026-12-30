#include <cstdio>
#include <string>
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    char buf[64]; if(scanf("%s",buf)!=1) return 0;
    std::string t(buf); std::string ops;
    int cur=n;
    while(true){
        int r=-1;
        for(int i=0;i<cur;i++) if(t[i]=='1') r=i;
        if(r<0) break;
        int s=r;
        while(s>0 && t[s-1]=='1') s--;
        for(int i=0;i<r+1;i++) ops+='A';
        for(int i=0;i<s;i++) ops+='B';
        cur=s;
    }
    printf("%d\n%s\n",(int)ops.size(),ops.c_str());
    return 0;
}
