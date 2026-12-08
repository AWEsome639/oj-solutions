#include <cstdio>
#include <string>
#include <set>
using namespace std;
int main(){
    char buf[100005];
    if(scanf("%s",buf)!=1)return 0;
    string s=buf;
    const char suits[4]={'P','K','H','T'};
    int cnt[4]={0,0,0,0};
    set<string> seen;
    for(size_t i=0;i+2<s.size();i+=3){
        string card=s.substr(i,3);
        if(seen.count(card)){ printf("GRESKA\n"); return 0; }
        seen.insert(card);
        for(int t=0;t<4;t++) if(card[0]==suits[t]) cnt[t]++;
    }
    printf("%d %d %d %d\n", 13-cnt[0], 13-cnt[1], 13-cnt[2], 13-cnt[3]);
    return 0;
}
