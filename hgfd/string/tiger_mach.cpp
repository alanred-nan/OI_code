#include <bits/stdc++.h>
#define ll long long
#define intt __int128
using namespace std;
ll a[17];
intt gcdd(intt a,intt b){
    if(a<b) swap(a,b);
    if(b==0){
        return a;
    }else{
        return gcdd(b,a%b);
    }
}
intt lcmm(intt a,intt b){
    return a/gcdd(a,b)*b;
}
void output(intt x){
    if(x==0)return;
    if(x>9)output(x/10);
    putchar(x%10+'0');
}
int init(string s){
    int nxt[100007];
    memset(nxt,0,sizeof(nxt));
    int len=s.size()-1,j=0;
    for(int i=2;i<=len;i++){
        while(s[i]!=s[j+1]&&j>0) j=nxt[j];
        if(s[i]==s[j+1]) j++;
        nxt[i]=j;
    }
    return (len%(len-nxt[len])==0)?len-nxt[len]:len;
}
int main(){
    //freopen("tiger.in","r",stdin);
    //freopen("tiger.out","w",stdout);
    int n;
    cin >> n;
    for(int i=1;i<=n;i++){
        cin >> a[i];
    }
    intt ans=1;
    for(int i=1;i<=n;i++){
        string s;
        cin >> s;
        s=" "+s;
        intt len=init(s),ret=len/gcdd(len,a[i]);
        ans=lcmm(ans,ret);
    }
    output(ans);
    return 0;
}