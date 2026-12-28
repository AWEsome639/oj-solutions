#include <bits/stdc++.h>
using namespace std;

struct FastHash {
    static const int SZ = 1 << 16;
    int key[SZ];
    int val[SZ];
    bool used[SZ];
    vector<int> touched;
    FastHash(){
        memset(key,-1,sizeof(key));
        memset(val,0,sizeof(val));
        memset(used,0,sizeof(used));
        touched.reserve(SZ/2);
    }
    void clear(){
        for(int idx:touched){ key[idx]=-1; val[idx]=0; used[idx]=false; }
        touched.clear();
    }
    int get(int k) const {
        unsigned h=(unsigned)k*2654435761u;
        int idx=(int)(h & (SZ-1));
        while(used[idx]){
            if(key[idx]==k) return val[idx];
            idx=(idx+1)&(SZ-1);
        }
        return 0;
    }
    void add(int k,int delta){
        unsigned h=(unsigned)k*2654435761u;
        int idx=(int)(h & (SZ-1));
        while(used[idx]){
            if(key[idx]==k){ val[idx]+=delta; return; }
            idx=(idx+1)&(SZ-1);
        }
        used[idx]=true; key[idx]=k; val[idx]=delta;
        touched.push_back(idx);
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; if(!(cin>>T)) return 0;
    FastHash prodCnt, goodSumCnt;
    static int sumCnt[10005];
    static char sumHasUnique[10005];
    static char goodSum[10005];
    static int sumCandCnt[10005];
    static int candA[10005], candB[10005];
    for(int caseNo=1; caseNo<=T; ++caseNo){
        int l,r; cin>>l>>r;
        ++l; --r; // numbers are chosen from the OPEN interval (l, r)
        if(r<=l){
            cout<<"case "<<caseNo<<"\n0\n";
            continue;
        }
        vector<pair<int,int>> pairs;
        pairs.reserve((r-l+1)*(r-l)/2 + 1);
        for(int a=l;a<r;a++) for(int b=a+1;b<=r;b++) pairs.push_back({a,b});
        prodCnt.clear(); goodSumCnt.clear();
        for(auto &pr:pairs) prodCnt.add(pr.first*pr.second,1);
        int slo=2*l, shi=2*r;
        for(int s=slo;s<=shi;s++){ sumCnt[s]=0; sumHasUnique[s]=0; goodSum[s]=0; sumCandCnt[s]=0; }
        for(auto &pr:pairs){
            int s=pr.first+pr.second;
            int p=pr.first*pr.second;
            sumCnt[s]++;
            if(prodCnt.get(p)==1) sumHasUnique[s]=1;
        }
        for(int s=slo;s<=shi;s++){
            if(sumCnt[s]>=2 && !sumHasUnique[s]) goodSum[s]=1;
        }
        for(auto &pr:pairs){
            int s=pr.first+pr.second;
            if(goodSum[s]) goodSumCnt.add(pr.first*pr.second,1);
        }
        for(auto &pr:pairs){
            int s=pr.first+pr.second;
            if(!goodSum[s]) continue;
            int p=pr.first*pr.second;
            if(prodCnt.get(p)>=2 && goodSumCnt.get(p)==1){
                if(sumCandCnt[s]==0){ candA[s]=pr.first; candB[s]=pr.second; }
                sumCandCnt[s]++;
            }
        }
        int ansCnt=0;
        for(int s=slo;s<=shi;s++) if(sumCandCnt[s]==1) ansCnt++;
        cout<<"case "<<caseNo<<"\n";
        cout<<ansCnt<<"\n";
        for(int s=slo;s<=shi;s++) if(sumCandCnt[s]==1)
            cout<<candA[s]<<" "<<candB[s]<<"\n";
    }
    return 0;
}
