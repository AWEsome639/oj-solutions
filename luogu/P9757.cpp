#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n,q;
    if(scanf("%d %d",&n,&q)!=2)return 0;
    vector<int> a(n), pos(n+1);
    for(int i=0;i<n;i++){ if(scanf("%d",&a[i])!=1) return 0; pos[a[i]]=i; }
    // good(i)：a[(i+1)%n] == a[i]+1（n 之后回到 1）
    auto good=[&](int i)->bool{
        int nx=a[(i+1)%n];
        int cur=a[i];
        return nx == (cur==n? 1 : cur+1);
    };
    int bad=0;
    if(n>=2) for(int i=0;i<n;i++) if(!good(i)) bad++;
    long long qq=q;
    while(qq--){
        int x,y; if(scanf("%d %d",&x,&y)!=2) return 0;
        if(n>=2){
            int p=pos[x], r=pos[y];
            // 受影响的 bad 位置：p-1,p,r-1,r（模 n）
            vector<int> aff;
            int cand[4]={p, r, (p-1+n)%n, (r-1+n)%n};
            for(int k=0;k<4;k++){
                bool dup=false;
                for(int t=0;t<(int)aff.size();t++) if(aff[t]==cand[k]) dup=true;
                if(!dup) aff.push_back(cand[k]);
            }
            for(int idx:aff) if(!good(idx)) bad--;
            swap(a[p], a[r]);
            pos[x]=r; pos[y]=p;
            for(int idx:aff) if(!good(idx)) bad++;
        }
        printf("%s\n", (n<2 || bad<=1)? "DA" : "NE");
    }
    return 0;
}
