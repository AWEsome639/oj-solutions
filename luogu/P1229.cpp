// P1229 遍历问题：给定前序 s1、后序 s2（字母互不相同），求可能的中序遍历个数。
// 结论：只有「仅有一个孩子」的结点会造成不确定（该孩子可左可右），每个这样的结点使方案数 ×2。
// 判定：前序中紧挨着的两个字符 s1[i], s1[i+1]（前者是后者的父或祖先链上的直接父），若在后序中
// s1[i+1] 恰好紧挨在 s1[i] 之前出现，则 s1[i] 只有一个孩子。
#include <cstdio>
#include <cstring>
int main(){
    static char s1[100005], s2[100005];
    if(scanf("%s",s1)!=1) return 0;
    if(scanf("%s",s2)!=1) return 0;
    int n=(int)strlen(s1);
    static int pos[26];
    for(int i=0;i<26;i++) pos[i]=-1;
    for(int j=0;j<n;j++) pos[s2[j]-'a']=j;
    int cnt=0;
    for(int i=0;i+1<n;i++){
        int j=pos[s1[i]-'a'];
        if(j-1>=0 && s2[j-1]==s1[i+1]) cnt++;
    }
    unsigned long long ans=1;
    for(int i=0;i<cnt;i++) ans*=2ULL;
    printf("%llu\n", ans);
    return 0;
}
