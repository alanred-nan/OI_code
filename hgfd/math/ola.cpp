#include <bits/stdc++.h>
using namespace std;
int vis[10000007],tot=0;
vector <int> v;
void init(){
    for(int i=2;i<=10000005;i++){
        if(!vis[i]){
            v.push_back(i);
            tot++;
        }
        for(int j=1;j<=tot&&i*v[j]<=10000005;j++){
            vis[i*v[j]]=1;
            if(i%v[j]==0)break;
        }
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    v.push_back(0);
    init();
    int n;
    cin >> n;
    for(int i=1;v[i]<=n;i++){
        cout << v[i]<<"\n";
    }
}