#include <bits/stdc++.h>
using namespace std;
int main(){
    int H,W; if(scanf("%d %d",&H,&W)!=2) return 0;
    static char line[1000];
    long long cnt[26]={0};
    for(int i=0;i<H;i++){
        scanf("%s", line);
        for(int j=0;j<W;j++) cnt[line[j]-'a']++;
    }
    long long c4 = (long long)(H/2)*(W/2);
    long long c2 = (long long)(H%2)*(W/2) + (long long)(W%2)*(H/2);
    long long c1 = (long long)(H%2)*(W%2);
    long long fours=0, oddcnt=0;
    for(int l=0;l<26;l++){ fours += cnt[l]/4; if(cnt[l]%2) oddcnt++; }
    if(fours>=c4 && oddcnt<=c1) printf("Yes\n"); else printf("No\n");
    return 0;
}
