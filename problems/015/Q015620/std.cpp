#include <bits/stdc++.h>
using namespace std;
const int N = 260;
const long long inf = 1LL << 60;
long long d[N][N];
vector<long long> a[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
    {
        fill(d[i] + 1, d[i] + n + 1, inf);
        d[i][i] = 0;
    }
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        d[u][v] = w;
    }
    int u;
    cin >> u;
    a[u].push_back(0);
    long long s = 0;
    for (int i = 1; i <= k; ++i)
    {
        int v;
        cin >> v;
        s += d[u][v];
        a[v].push_back(s);
        u = v;
    }
    for (int z = 1; z <= n; ++z)
    {
        for (int x = 1; x <= n; ++x)
        {
            for (int y = 1; y <= n; ++y)
                d[x][y] = min(d[x][y], d[x][z] + d[z][y]);
        }
    }
    long long cnt = 0, ans = 0;
    for (int x = 1; x <= n; ++x)
    {
        for (int y = 1; y <= n; ++y)
        {
            if (x == y || d[x][y] == inf)
                continue;
            long long sum = 0;
            int p = 0;
            for (long long t : a[y])
            {
                long long lim = t - 2 * d[x][y];
                while (p < int(a[x].size()) && a[x][p] < lim)
                    sum += a[x][p++];
                cnt += p;
                ans += p * lim - sum;
            }
        }
    }
    cout << cnt << " " << ans;
}
