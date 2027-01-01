#include <bits/stdc++.h>
using namespace std;
const int N = 305;
const int mod = 1000000007;
struct Edge
{
    int to, t;
};
vector<Edge> e[N];
int k, f[N][155][2];
void dfs(int u, int p)
{
    f[u][0][0] = 1;
    for (auto v : e[u])
    {
        if (v.to == p)
            continue;
        dfs(v.to, u);
        int g[155][2] = {};
        for (int a = 0; a <= k; ++a)
        {
            for (int b = 0; b <= 1; ++b)
            {
                if (!f[u][a][b])
                    continue;
                for (int c = 0; a + c <= k; ++c)
                {
                    for (int d = 0; d <= 1; ++d)
                    {
                        if (!f[v.to][c][d])
                            continue;
                        long long w = 1LL * f[u][a][b] * f[v.to][c][d];
                        for (int t = 0; t <= 1; ++t)
                        {
                            if (v.t != 2 && t != v.t)
                                continue;
                            int x = a + c + d, y = b || (t && !d);
                            if (x + y <= k)
                                g[x][y] = (g[x][y] + w) % mod;
                        }
                    }
                }
            }
        }
        memcpy(f[u], g, sizeof g);
    }
}
int main()
{
    int n;
    cin >> n >> k;
    for (int i = 1; i < n; ++i)
    {
        int x, y, t;
        cin >> x >> y >> t;
        e[x].push_back({y, t});
        e[y].push_back({x, t});
    }
    dfs(1, 0);
    int ans = f[1][k][0];
    if (k)
        ans = (ans + f[1][k - 1][1]) % mod;
    cout << ans;
}
