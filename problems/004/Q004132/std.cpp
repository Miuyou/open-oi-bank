#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int w[N], adj[N];
long long f[1 << 20];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &w[i]);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        adj[y] |= 1 << (x - 1);
        if (y <= k)
            adj[x] |= 1 << (y - 1);
    }
    for (int i = k + 1; i <= n; ++i)
        f[adj[i]] += max(w[i], 0);
    int all = (1 << k) - 1;
    for (int i = 0; i < k; ++i)
    {
        for (int s = 0; s <= all; ++s)
        {
            if (s >> i & 1)
                f[s] += f[s ^ (1 << i)];
        }
    }
    long long ans = 0;
    for (int s = 0; s <= all; ++s)
    {
        long long sum = f[all ^ s];
        bool ok = true;
        for (int i = 1; i <= k; ++i)
        {
            if (!(s >> (i - 1) & 1))
                continue;
            if (adj[i] & s)
                ok = false;
            sum += w[i];
        }
        if (ok)
            ans = max(ans, sum);
    }
    cout << ans;
}
