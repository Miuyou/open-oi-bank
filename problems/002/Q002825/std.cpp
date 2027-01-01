#include <bits/stdc++.h>
using namespace std;
const int N = 350 + 10;
const long long inf = 1LL << 60;
int n, w[N][N], d[N];
bool vis[N];
long long prim(int ban)
{
    fill(d + 1, d + n + 1, INT_MAX);
    fill(vis + 1, vis + n + 1, false);
    vis[ban] = true;
    d[ban == 1 ? 2 : 1] = 0;
    long long ans = 0;
    for (int i = 1; i < n; ++i)
    {
        int u = 0;
        for (int j = 1; j <= n; ++j)
        {
            if (!vis[j] && (!u || d[j] < d[u]))
                u = j;
        }
        if (d[u] == INT_MAX)
            return inf;
        vis[u] = true;
        ans += d[u];
        for (int j = 1; j <= n; ++j)
        {
            if (!vis[j] && w[u][j] != -1)
                d[j] = min(d[j], w[u][j]);
        }
    }
    return ans;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            scanf("%d", &w[i][j]);
    }
    int id = 0;
    long long best = inf;
    for (int i = 1; i <= n; ++i)
    {
        long long t = prim(i);
        if (t < best)
        {
            best = t;
            id = i;
        }
    }
    if (!id)
        cout << -1;
    else
        cout << best << " " << id;
}
