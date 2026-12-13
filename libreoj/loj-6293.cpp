#include <bits/stdc++.h>
using namespace std;
int main(){
    vector<string> lines;
    string line;
    while(getline(cin,line)) lines.push_back(line);
    vector<vector<int>> a;
    for(size_t t=0;t<lines.size();t++){
        vector<int> row; int x;
        stringstream ss(lines[t]);
        while(ss>>x) row.push_back(x);
        if(!row.empty()) a.push_back(row);
    }
    int n,m;
    if(a[0].size()==2){
        n=a[0][0]; m=a[0][1];
        a.erase(a.begin());
    } else {
        n=(int)a.size(); m=(int)a[0].size();
    }
    vector<vector<int>> h(n, vector<int>(m));
    for(int i=0;i<n;i++) for(int j=0;j<m;j++) h[i][j]=a[i][j];
    vector<vector<int>> level(n, vector<int>(m,0));
    vector<vector<char>> vis(n, vector<char>(m,0));
    priority_queue<pair<int,pair<int,int>>, vector<pair<int,pair<int,int>>>, greater<pair<int,pair<int,int>>>> pq;
    for(int i=0;i<n;i++) for(int j=0;j<m;j++){
        if(i==0||i==n-1||j==0||j==m-1){
            level[i][j]=h[i][j]; vis[i][j]=1;
            pq.push(make_pair(h[i][j], make_pair(i,j)));
        }
    }
    int dx[4]={-1,1,0,0}, dy[4]={0,0,-1,1};
    while(!pq.empty()){
        pair<int,pair<int,int>> cur=pq.top(); pq.pop();
        int lv=cur.first, x=cur.second.first, y=cur.second.second;
        for(int d=0;d<4;d++){
            int nx=x+dx[d], ny=y+dy[d];
            if(nx<0||nx>=n||ny<0||ny>=m||vis[nx][ny]) continue;
            vis[nx][ny]=1;
            level[nx][ny]=max(h[nx][ny], lv);
            pq.push(make_pair(level[nx][ny], make_pair(nx,ny)));
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            int w=level[i][j]-h[i][j];
            if(j) cout<<' ';
            cout<<w;
        }
        cout<<'\n';
    }
    return 0;
}
// Time: O(nm log(nm)), Memory: O(nm)
