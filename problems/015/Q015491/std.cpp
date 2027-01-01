#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> g[N];
int fa[N], ord[N], cnt[N][3];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c;
        ++cnt[i][c - 1];
    }
    for (int i = 1; i < n; ++i)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int tot = 1;
    ord[1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x = ord[i];
        for (int y : g[x])
            if (y != fa[x])
            {
                fa[y] = x;
                ord[++tot] = y;
            }
    }
    for (int i = n; i >= 2; --i)
    {
        int x = ord[i];
        for (int j = 0; j < 3; ++j)
            cnt[fa[x]][j] += cnt[x][j];
    }
    long long ans = 0;
    for (int x = 1; x <= n; ++x)
    {
        long long f[8] = {1};
        for (int y : g[x])
        {
            long long t[8];
            copy(f, f + 8, t);
            for (int j = 0; j < 3; ++j)
            {
                int v = y == fa[x] ? cnt[1][j] - cnt[x][j] : cnt[y][j];
                for (int s = 0; s < 8; ++s)
                    if (!(s >> j & 1))
                    {
                        t[s | (1 << j)] += f[s] * v;
                    }
            }
            copy(t, t + 8, f);
        }
        ans += f[7];
    }
    cout << ans;
}
