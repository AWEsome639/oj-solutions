// P1701 [USACO19OPEN] Cow Evolution B
// 判定能否用一棵"特性只增不减"的进化树解释所有子种群。
// 递归：当前组 g 的公共特性视为祖先已获得；若 g 只有 1 个成员则合法；
// 否则尝试用某个特性 t（在 g 中出现但不普遍）把 g 分成"有 t"与"无 t"两半，
// 要求这个划分是"干净的"：有 t 那半中出现的、非公共的特性，不能在无 t 那半出现；
// 两半都能递归成立即可。
#include <cstdio>
#include <cstring>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
static int N,K;
static unsigned long long mask[30];   // 每个子种群特性集合（位集，最多 25 种特性）
static int M;                          // 特性总数
static char nameBuf[30][24];
static int getId(const char*s){
    for(int i=0;i<M;i++) if(strcmp(nameBuf[i],s)==0) return i;
    strcpy(nameBuf[M],s); return M++;
}
static bool solve(vector<int>& g){
    if(g.size()<=1) return true;
    unsigned long long common=~0ULL;
    for(int idx:g) common &= mask[idx];
    unsigned long long all=0;
    for(int idx:g) all |= mask[idx];
    unsigned long long cand = all & ~common;        // 可能的划分特性
    // 尝试每个候选特性
    for(int t=0;t<M;t++){
        if(!((cand>>t)&1ULL)) continue;
        vector<int> A,B;
        for(int idx:g) ((mask[idx]>>t)&1ULL)? A.push_back(idx) : B.push_back(idx);
        if(A.empty()||B.empty()) continue;
        // 干净性检查：A 中出现的非公共特性不能出现在 B
        unsigned long long aAll=0;
        for(int idx:A) aAll|=mask[idx];
        unsigned long long bAll=0;
        for(int idx:B) bAll|=mask[idx];
        unsigned long long extraA = aAll & ~common;
        if(extraA & bAll) continue;                 // 不干净
        // 对称地，B 中出现的非公共特性也不能出现在 A
        unsigned long long extraB = bAll & ~common;
        if(extraB & aAll) continue;
        if(solve(A) && solve(B)) return true;
    }
    return false;
}
int main(){
    if(scanf("%d",&N)!=1) return 0;
    for(int i=0;i<N;i++){
        scanf("%d",&K);
        for(int j=0;j<K;j++){
            char s[32]; scanf("%s",s);
            int id=getId(s);
            mask[i] |= (1ULL<<id);
        }
    }
    vector<int> g; for(int i=0;i<N;i++) g.push_back(i);
    printf("%s\n", solve(g)? "yes":"no");
    return 0;
}
