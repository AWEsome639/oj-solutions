#include <bits/stdc++.h>
using namespace std;
int par[26];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
void uni(int a,int b){ a=find(a); b=find(b); if(a!=b) par[a]=b; }
void pr(__int128 v){ if(v==0){ putchar('0'); putchar('\n'); return; } char buf[64]; int n=0; while(v>0){ buf[n++]='0'+(int)(v%10); v/=10; } for(int i=n-1;i>=0;i--) putchar(buf[i]); putchar('\n'); }
int main(){
    int n; scanf("%d",&n);
    char s1[32], s2[32]; scanf("%s %s",s1,s2);
    for(int i=0;i<26;i++) par[i]=i;
    int fixed[26]; for(int i=0;i<26;i++) fixed[i]=-1;
    bool bad=false;
    for(int i=0;i<n;i++){
        char x=s1[i], y=s2[i];
        bool lx = (x>='A'&&x<='Z'), ly = (y>='A'&&y<='Z');
        if(lx&&ly) uni(x-'A', y-'A');
        else if(lx&&!ly){ int d=y-'0'; int c=find(x-'A'); if(fixed[c]>=0 && fixed[c]!=d) bad=true; else fixed[c]=d; }
        else if(!lx&&ly){ int d=x-'0'; int c=find(y-'A'); if(fixed[c]>=0 && fixed[c]!=d) bad=true; else fixed[c]=d; }
        else { if(x!=y) bad=true; }
    }
    if(bad){ printf("0\n"); return 0; }
    // propagate fixed to roots
    for(int i=0;i<26;i++){ int c=find(i); if(fixed[i]>=0){ if(fixed[c]>=0 && fixed[c]!=fixed[i]) bad=true; else fixed[c]=fixed[i]; } }
    if(bad){ printf("0\n"); return 0; }
    // count free components that contain a letter
    bool has[26]={false};
    for(int i=0;i<n;i++){ if(s1[i]>='A'&&s1[i]<='Z') has[find(s1[i]-'A')]=true; if(s2[i]>='A'&&s2[i]<='Z') has[find(s2[i]-'A')]=true; }
    int g=0;
    for(int c=0;c<26;c++) if(find(c)==c && has[c] && fixed[c]<0) g++;
    __int128 tot=1; for(int i=0;i<g;i++) tot*=10;
    // leading
    bool leadLetter = (s1[0]>='A'&&s1[0]<='Z');
    if(leadLetter){
        int c=find(s1[0]-'A');
        if(fixed[c]<0){ __int128 sub=1; for(int i=0;i<g-1;i++) sub*=10; tot-=sub; }
    }
    pr(tot);
    return 0;
}
