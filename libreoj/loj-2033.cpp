#include <bits/stdc++.h>
using namespace std;
const int MAXN = 200005;
int len_[MAXN], link_[MAXN], last_, sz;
map<int,int> trans[MAXN];
long long ans;
void init(){ sz=1; last_=0; len_[0]=0; link_[0]=-1; ans=0; }
void extend(int c){
    int cur = sz++; len_[cur]=len_[last_]+1; trans[cur].clear();
    int p=last_;
    while(p!=-1 && !trans[p].count(c)){ trans[p][c]=cur; p=link_[p]; }
    if(p==-1) link_[cur]=0;
    else{
        int q=trans[p][c];
        if(len_[p]+1==len_[q]) link_[cur]=q;
        else{
            int clone=sz++; len_[clone]=len_[p]+1; link_[clone]=link_[q]; trans[clone]=trans[q];
            while(p!=-1 && trans[p].count(c) && trans[p][c]==q){ trans[p][c]=clone; p=link_[p]; }
            link_[q]=link_[cur]=clone;
        }
    }
    last_=cur;
    ans += (long long)(len_[cur]-len_[link_[cur]]);
}
int main(){
    int n; 
    if(scanf("%d",&n)!=1) return 0;
    init();
    for(int i=0;i<n;i++){ int x; scanf("%d",&x); extend(x); printf("%lld\n",ans); }
    return 0;
}
