#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 300000 + 10;
ll t[N], ans[N];
int d[N];
queue<int> q[2];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%lld%d", &t[i], &d[i]);
    ll now = 0;
    int p = 1, last = 0, cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (q[0].empty() && q[1].empty() && t[p] > now)
        {
            now = t[p];
            cnt = 0;
        }
        while (p <= n && t[p] <= now)
        {
            q[d[p]].push(p);
            p++;
        }
        int x = 0;
        if (q[0].empty())
            x = 1;
        else if (!q[1].empty() && cnt)
            x = last ^ (cnt >= k);
        int u = q[x].front();
        q[x].pop();
        ans[u] = now++;
        if (last != x)
            cnt = 0;
        last = x;
        cnt++;
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", ans[i], i == n ? '\n' : ' ');
}
