/*
#include <bits/stdc++.h>
using namespace std;
int n,m,w;
struct node{
    int fr,to,val;
};
vector <node> e;
long long dis[100007];
int BF(){
    for(int i=1;i<=n;i++){
        dis[i]=100;
    }
    dis[0]=0;
    for(int i=1;i<n;i++){
        int flag=0;
        for(auto it:e){
            if(dis[it.to]<dis[it.fr]+it.val){
                dis[it.to]=dis[it.fr]+it.val;
                flag=1;
            }
        }
        if(!flag) break;
    }
    for(auto it:e){
        if(dis[it.to]<dis[it.fr]+it.val){
            return 1;
        }
    }
    return 0;
}
int read(){
    char c=getchar();
    int a=0;
    while(c<'0'||c>'9') c=getchar();
    while(c>='0'&&c<='9'){
        a=a*10+c-'0';
        c=getchar();
    }
    return a;
}
int main(){
    n=read();
    m=read();
    for(int i=1;i<=m;i++){
        int a=read(),b=read();
        e.push_back({b,a,1});
    }
    if(BF()){
        cout << "impossible";
    }else{
        long long ans=0;
        for(int i=1;i<=n;i++){
            ans+=dis[i];
        }
        cout << ans;
    }

}
*/
#include <bits/stdc++.h>
using namespace std;
const int N = 100007;
int n, m;
struct ed{
    int to,val;
};
vector<ed> e[N];

long long dis[N];
int cnt[N];
bool vis[N];
bool spfa() {
    long long sum=0,num=1;
    deque<int> q;
    for (int i = 1; i <= n; i++) {
        dis[i] = 100;
        vis[i] = 0;
        cnt[i] = 1;
        q.push_back(i);
        sum+=i;
    }
    while (!q.empty()) {
		tmp=q.front();
		while(dis[tmp]*num>sum){
			q.pop_front();
			q.push_back(tmp);
			tmp=q.front();
		}
		q.pop_front();
		sum-=dis[tmp];
        num--;

        int u=q.front();
        q.pop_front();
        vis[u]=1;
        for (auto &it:e[u]) {
            int v=it.to,w=it.val;
            if(dis[v]<dis[u]+w) {
                dis[v]=dis[u]+w;
                if(vis[v]){
                    if (++cnt[v]>n) return 1;
                    if(!q.empty()&&dis[v]>dis[q.front()]){
                        q.push_back(v);
                    }
                    sum+=dis[v];
                    num++;
                    else q.push_front(v);
                    vis[v]=0;
                }
            }
        }
    }
    return 0;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> n >> m;
    for(int i=1;i<=m;i++) {
        int a,b;
        cin >>a>>b;
        e[b].push_back({a,1});
    }
    if(spfa()){
        cout << "impossible";
    }else{
        long long ans = 0;
        for(int i=1;i<=n;i++)ans+=dis[i];
        cout << ans;
    }
}