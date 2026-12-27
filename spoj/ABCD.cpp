#include <bits/stdc++.h>
using namespace std;
struct Frame { int i, prev, nCand, nxt; int cand[4]; };
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    char buf[100005];
    if(scanf("%s",buf)!=1) return 0;
    string top(buf);
    int L=2*N;
    int need[4]={0,0,0,0};
    for(char ch: top) need[ch-'A']++;
    for(int c=0;c<4;c++) need[c]=N-need[c];
    vector<int> chosen(L,0);
    vector<Frame> st;
    st.reserve(L);
    auto makeFrame=[&](int i,int prev)->Frame{
        Frame f; f.i=i; f.prev=prev; f.nxt=0; f.nCand=0;
        int forb=top[i]-'A';
        int nx = (i+1<L)? (top[i+1]-'A') : -1;
        for(int j=0;j<4;j++){
            if(j==forb || j==prev || need[j]<=0) continue;
            f.cand[f.nCand++]=j;
        }
        int k=f.nCand;
        // insertion sort by key: need desc, next top color first
        for(int a=1;a<k;a++){
            int key=f.cand[a];
            int b=a-1;
            auto keyOf=[&](int j){
                return pair<int,int>(-need[j], (j==nx)?0:1);
            };
            while(b>=0 && keyOf(key) < keyOf(f.cand[b])){
                f.cand[b+1]=f.cand[b]; b--;
            }
            f.cand[b+1]=key;
        }
        return f;
    };
    st.push_back(makeFrame(0,-1));
    bool found=false;
    while(!st.empty()){
        Frame &f=st.back();
        if(f.nxt>=f.nCand){
            int i=f.i;
            st.pop_back();
            if(i>0) need[chosen[i-1]]++;
            continue;
        }
        int j=f.cand[f.nxt++];
        need[j]--;
        chosen[f.i]=j;
        if(f.i==L-1){ found=true; break; }
        st.push_back(makeFrame(f.i+1,j));
    }
    if(!found) return 0;
    string out(L,'A');
    for(int i=0;i<L;i++) out[i]=(char)('A'+chosen[i]);
    printf("%s\n", out.c_str());
    return 0;
}
