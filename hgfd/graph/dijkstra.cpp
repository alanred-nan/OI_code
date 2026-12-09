#include <bits/stdc++.h>
using namespace std;
struct node{
    long long to,val;
    bool operator >(const node &other)const{
        return val>other.val;
    }
};
struct f{
    long long u,w;
};
vector <f> e[100007];
int n,m;
long long dis[100007],vis[100007];
long long dijkstra(){
    priority_queue<node,vector<node>,greater<node> >q;
    memset(dis,0x3f,sizeof(dis));
    dis[1]=0;
    q.push({1,0});
    while(q.size()){
        int u=q.top().to;
        q.pop();
        if(vis[u]) continue;
        vis[u]=1;
        for(auto it:e[u]){
            if(dis[it.u]>=dis[u]+it.w){
                dis[it.u]=dis[u]+it.w;
                q.push({it.u,dis[it.u]});
            }
        }
    }
    return dis[n];
}
int main(){
    cin >> n >> m;
    for(int i=1;i<=m;i++){
        long long u,v,w;
        cin >> u >> v >> w;
        e[u].push_back({v,w});
        e[v].push_back({u,w});
    }
    cout << dijkstra();
}