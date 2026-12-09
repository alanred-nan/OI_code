#include <bits/stdc++.h>
using namespace std;
int n,m,d,a,b;
struct node{
    int to,val;
};
vector <node> e[100007];
struct f{
    long long to,val;
    bool operator >(const f &other)const{
        return val>other.val;
    }
};
map <pair<int,int>,bool> mp;
long long dis[100007],vis[100007];
long long dijkstra(){
    priority_queue<f,vector<f>,greater<f> >q;
    memset(dis,0x3f,sizeof(dis));
    memset(vis,0,sizeof(vis));
    dis[a]=0;
    q.push({a,0});
    while(q.size()){
        int u=q.top().to;
        q.pop();
        if(vis[u]) continue;
        vis[u]=1;
        for(auto it:e[u]){
            if(dis[it.to]>=dis[u]+it.val){
                dis[it.to]=dis[u]+it.val;
                q.push({it.to,dis[it.to]});
            }
        }
    }
    return dis[b];
}
int main(){
    while(cin >> n >> m){
        if(n==0&&m==0) break;
        mp.clear();
        for(int i=1;i<=n;i++){
            e[i].clear();
        }
        for(int i=1;i<=m;i++){
            int u,v,w;
            cin >> u >> v >> w;
            e[u].push_back({v,w});
            e[v].push_back({u,w});
        }
        cin >> d;
        for(int i=1;i<=d;i++){
            int u,v;
            cin >> u >> v;
            mp[make_pair(u,v)]=1;
            mp[make_pair(v,u)]=1;
        }
        for(int i=1;i<=n;i++){
            for(auto &it:e[i]){
                it.val=(mp[make_pair(i,it.to)]?it.val:0);
            }
        }
        cin >> a >> b;
        long long ans=dijkstra();
        cout << (ans==0x3f3f3f3f3f3f3f3f?-1:ans)<<endl;
    }

}