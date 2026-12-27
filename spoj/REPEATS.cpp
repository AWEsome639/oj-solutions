#include <bits/stdc++.h>
using namespace std;
static vector<int> suffix_array(const string &sin){
    string s=sin;
    s.push_back(char(0));
    int n=(int)s.size();
    vector<int> p(n), c(n);
    vector<int> cnt(max(256,n),0);
    for(int i=0;i<n;i++) cnt[(unsigned char)s[i]]++;
    for(int i=1;i<256;i++) cnt[i]+=cnt[i-1];
    for(int i=0;i<n;i++) p[--cnt[(unsigned char)s[i]]]=i;
    c[p[0]]=0; int classes=1;
    for(int i=1;i<n;i++){
        if(s[p[i]]!=s[p[i-1]]) classes++;
        c[p[i]]=classes-1;
    }
    vector<int> pn(n), cn(n);
    for(int h=0;(1<<h)<n;h++){
        int shift=1<<h;
        for(int i=0;i<n;i++){ pn[i]=p[i]-shift; if(pn[i]<0) pn[i]+=n; }
        fill(cnt.begin(), cnt.begin()+classes, 0);
        for(int i=0;i<n;i++) cnt[c[pn[i]]]++;
        for(int i=1;i<classes;i++) cnt[i]+=cnt[i-1];
        for(int i=n-1;i>=0;i--) p[--cnt[c[pn[i]]]]=pn[i];
        cn[p[0]]=0; classes=1;
        for(int i=1;i<n;i++){
            pair<int,int> cur={c[p[i]], c[(p[i]+shift)%n]};
            pair<int,int> prev={c[p[i-1]], c[(p[i-1]+shift)%n]};
            if(cur!=prev) classes++;
            cn[p[i]]=classes-1;
        }
        c.swap(cn);
    }
    // p[0] is sentinel at index sin.size()
    vector<int> sa;
    sa.reserve(n-1);
    for(int i=1;i<n;i++) sa.push_back(p[i]);
    return sa;
}
struct LCPQuery {
    int m;
    vector<int> rankv, lg, lcp;
    vector<vector<int>> st;
    void build(const string &t){
        m=(int)t.size();
        vector<int> sa=suffix_array(t);
        rankv.assign(m,0);
        for(int i=0;i<m;i++) rankv[sa[i]]=i;
        lcp.assign(m,0);
        int k=0;
        for(int i=0;i<m;i++){
            int r=rankv[i];
            if(r==0){ k=0; continue; }
            int j=sa[r-1];
            while(i+k<m && j+k<m && t[i+k]==t[j+k]) k++;
            lcp[r]=k;
            if(k) k--;
        }
        lg.assign(m+1,0);
        for(int i=2;i<=m;i++) lg[i]=lg[i/2]+1;
        int K=lg[m]+1;
        st.assign(K, vector<int>(m));
        st[0]=lcp;
        for(int kk=1;kk<K;kk++){
            int len=1<<kk, half=1<<(kk-1);
            for(int i=0;i+len<=m;i++) st[kk][i]=min(st[kk-1][i], st[kk-1][i+half]);
        }
    }
    int query(int i,int j) const {
        if(i==j) return m-i;
        int ri=rankv[i], rj=rankv[j];
        if(ri>rj) swap(ri,rj);
        int l=ri+1, r=rj;
        int len=r-l+1;
        int k=lg[len];
        return min(st[k][l], st[k][r-(1<<k)+1]);
    }
};
int main(){
    int H;
    if(scanf("%d",&H)!=1) return 0;
    string out;
    while(H--){
        int n; scanf("%d",&n);
        string s; s.reserve(n);
        while((int)s.size()<n){
            char buf[8]; scanf("%s",buf);
            s.push_back(buf[0]);
        }
        if(n<=1){ out+="1\n"; continue; }
        string rs=s; reverse(rs.begin(),rs.end());
        string t=s; t.push_back(char(1)); t+=rs;
        LCPQuery q; q.build(t);
        int ans=1;
        for(int l=1;l<=n;l++){
            for(int i=0;i+l<n;i+=l){
                int a=q.query(i, i+l);
                int b=0;
                if(i>0){
                    b=q.query(2*n-i+1, 2*n-i-l+1);
                }
                int cand=1+(a+b)/l;
                if(cand>ans) ans=cand;
            }
        }
        out += to_string(ans); out += '\n';
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
