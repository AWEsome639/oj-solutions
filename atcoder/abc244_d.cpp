#include <cstdio>
#include <string>
int main(){
    char buf[16];
    std::string s[3], t[3];
    for(int i=0;i<3;i++){ if(scanf("%s",buf)!=1) return 0; s[i]=buf; }
    for(int i=0;i<3;i++){ if(scanf("%s",buf)!=1) return 0; t[i]=buf; }
    int p[3];
    for(int i=0;i<3;i++){ p[i]=-1; for(int j=0;j<3;j++) if(s[i]==t[j]) p[i]=j; }
    int vis[3]={0,0,0}, cyc=0;
    for(int i=0;i<3;i++) if(!vis[i]){ cyc++; int x=i; while(!vis[x]){ vis[x]=1; x=p[x]; } }
    printf("%s\n", ((3-cyc)%2==0)?"Yes":"No");
    return 0;
}
