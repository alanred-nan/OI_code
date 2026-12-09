#include <bits/stdc++.h>
using namespace std;
struct edge{
    int to,w,id;
};
vector <edge> adj[1000007];
vector <pair<int,int>  >edge_graph[1000007]; // 边图
int u[1000007],v[1000007],w[1000007];
int n,m,s,t;
int dis[1000007];
int q[1000007];
bool check(int k){
    memset(dis,0,sizeof(int)*(m+1));
    int hd=0,tl=0;
    for(auto it:adj[s]){
        if(w[it.id]<=k){
            dis[it.id]=1;
            q[tl++]=it.id;
        }
    }
    while(hd<tl){
        int nx=q[hd++];
        int cur_u=u[nx];
        int cur_v=v[nx];
        int cur_w=w[nx];

        if(cur_v==t) return 1;
        for(auto it:adj[cur_v]){
            int vv=it.id;
            int it_w=w[vv];
            if(dis[vv]==0&&cur_w+it_w<=k){
                dis[vv]=1;
                q[tl++]=vv;
            }
        }
    }
    return 0;
}

int main(){
    freopen("travel.in","r",stdin);
    freopen("travel.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int mx=0;
    cin >> n >> m >> s >> t;
    for(int i=1;i<=m;i++) {
        cin >>u[i]>>v[i]>>w[i];
        adj[u[i]].push_back({v[i],w[i],i});
        mx=max(mx,w[i]);
    }
    int l=0,r=2*mx;
    int ans=-1;
    while(l<=r){
        int mid=(l+r)/2;
        if(check(mid)){
            ans=mid;
            r=mid-1;
        } else{
            l=mid+1;
        }
    }
    cout << ans << endl;
    return 0;
}