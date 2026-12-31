#include <cstdio>
#include <vector>
#include <string>
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n,k; scanf("%d %d",&n,&k);
        std::vector<char> s(n+2);
        scanf("%s",&s[0]+0);
        long long total=0;
        for(int i=0;i<n;i++) if(s[i]=='1') total++;
        long long ones=0, zeros=0; long long ok=0;
        for(int i=0;i<n;i++){
            if(s[i]=='1') ones++; else if(s[i]=='0') zeros++;
            if(i>=k){ if(s[i-k]=='1') ones--; else if(s[i-k]=='0') zeros--; }
            if(i>=k-1 && zeros==0 && ones==total) ok++;
        }
        printf("%s\n", ok==1? "Yes":"No");
    }
    return 0;
}
