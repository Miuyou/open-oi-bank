#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int cnt[N], ed[N];
int main()
{
    int n, day;
    cin >> n;
    long long stock = 0;
    queue<function<bool(long long &)>> q;
    for (day = 1; day <= n; ++day)
    {
        long long a, x, y, k;
        cin >> a >> x >> y >> k;
        stock += a;
        q.push([id = day, x, y, k, &day](long long &s) mutable
               {
            if(s<x)return false;
            long long t=min(k,(s-y)/(x-y));
            s-=t*(x-y);
            k-=t;
            cnt[id]+=t;
            if(k)return false;
            ed[id]=day;
            return true; });
        while (!q.empty() && q.front()(stock))
            q.pop();
    }
    for (int i = 1; i <= n; ++i)
        cout << cnt[i] << " " << ed[i] << "\n";
}
