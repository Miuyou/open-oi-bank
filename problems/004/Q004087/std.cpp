#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, mod = 1000000007;
int p[N], a[N], b[N], deg[N];
int main()
{
    int n;
    cin >> n;
    long long ans = 0, ways = 1;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d%d", &p[i], &a[i], &b[i]);
        deg[p[i]]++;
        ans += min(a[i], b[i]);
    }
    queue<int> q;
    for (int i = 1; i <= n; ++i)
    {
        if (!deg[i])
            q.push(i);
    }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        if (a[x] == b[x])
            ways = ways * 2 % mod;
        if (!--deg[p[x]])
            q.push(p[x]);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!deg[i])
            continue;
        int low = INT_MAX, cnt = 0;
        long long mul = 1;
        for (int j = i; deg[j]; j = p[j])
        {
            deg[j] = 0;
            if (a[j] == b[j])
                mul = mul * 2 % mod;
            int w = b[j] - a[j];
            if (w < low)
            {
                low = w;
                cnt = 1;
            }
            else if (w == low)
                cnt++;
        }
        if (low > 0)
        {
            ans += low;
            mul = cnt;
        }
        else if (!low)
            mul = (mul + mod - 1) % mod;
        ways = ways * mul % mod;
    }
    cout << ans << " " << ways;
}
