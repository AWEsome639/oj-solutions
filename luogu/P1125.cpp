// P1125 [NOIP2008 提高组] 笨小猴
// 统计单词里每个出现过的字母的出现次数：maxn 为最大次数，minn 为最小次数（只统计出现过的字母）。
// 若 maxn-minn 是质数 → 输出 "Lucky Word" 与该差值，否则输出 "No Answer" 与 0。
#include <cstdio>
#include <cstring>
static bool isPrime(int x){
    if(x<2) return false;
    for(int i=2;(long long)i*i<=x;i++) if(x%i==0) return false;
    return true;
}
int main(){
    static char s[256];
    if(scanf("%255s",s)!=1) return 0;
    int cnt[26]={0};
    for(int i=0;s[i];i++) cnt[s[i]-'a']++;
    int mx=0, mn=1<<30;
    for(int i=0;i<26;i++){
        if(cnt[i]>0){
            if(cnt[i]>mx) mx=cnt[i];
            if(cnt[i]<mn) mn=cnt[i];
        }
    }
    int d=mx-mn;
    if(isPrime(d)) printf("Lucky Word\n%d\n", d);
    else printf("No Answer\n0\n");
    return 0;
}
