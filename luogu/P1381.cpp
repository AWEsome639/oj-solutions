#include <cstdio>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    unordered_map<string,int> id;
    char buf[32];
    for(int i=0;i<n;i++){
        if(scanf("%s",buf)!=1) return 0;
        string s=buf;
        if(!id.count(s)) id[s]=(int)id.size();
    }
    int m; if(scanf("%d",&m)!=1)return 0;
    vector<int> a(m,-1);
    for(int i=0;i<m;i++){
        if(scanf("%s",buf)!=1) return 0;
        string s=buf;
        auto it=id.find(s);
        if(it!=id.end()) a[i]=it->second;
    }
    int bestCnt=0, bestLen=0;
    vector<int> cnt(id.size(),0);
    int cur=0, left=0;
    for(int right=0;right<m;right++){
        if(a[right]>=0){
            if(cnt[a[right]]==0) cur++;
            cnt[a[right]]++;
        }
        while(left<=right){
            if(a[left]<0){ left++; continue; }
            if(cnt[a[left]]>1){ cnt[a[left]]--; left++; continue; }
            break;
        }
        int len=right-left+1;
        if(cur>bestCnt){ bestCnt=cur; bestLen=len; }
        else if(cur==bestCnt) bestLen=min(bestLen,len);
    }
    printf("%d\n%d\n", bestCnt, bestLen);
    return 0;
}
