#include <bits/stdc++.h>
using namespace std;
const int N = 100010, M = N * 22;
long long cnt[M];
int n, a[N], w[N], rt[N], ls[M], rs[M], tot;
long long s[M];
int add(int x, int l, int r, int i, int d)
{
    int p = ++tot;
    s[p] = s[x] + 1LL * i * d;
    cnt[p] = cnt[x] + d;
    if (l < r)
    {
        int m = (l + r) / 2;
        ls[p] = i <= m ? add(ls[x], l, m, i, d) : ls[x];
        rs[p] = i > m ? add(rs[x], m + 1, r, i, d) : rs[x];
    }
    return p;
}

int fa[N][18], dep[N];
vector<int> v[N];
int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    for (int i = 17; i >= 0; --i)
        if (dep[fa[x][i]] >= dep[y])
            x = fa[x][i];
    if (x == y)
        return x;
    for (int i = 17; i >= 0; --i)
        if (fa[x][i] != fa[y][i])
        {
            x = fa[x][i];
            y = fa[y][i];
        }
    return fa[x][0];
}
void dfs(int x, int f)
{
    fa[x][0] = f;
    dep[x] = dep[f] + 1;
    for (int i = 1; i < 18; ++i)
        fa[x][i] = fa[fa[x][i - 1]][i - 1];
    rt[x] = add(rt[f], 1, n, a[x], w[x]);
    for (int y : v[x])
        if (y != f)
            dfs(y, x);
}

int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    while (q--)
    {
        int x, y;
        long long k;
        cin >> x >> y >> k;
        int z = lca(x, y);
        int u[4] = {rt[x], rt[y], rt[z], rt[fa[z][0]]};
        int l = 1, r = n;
        long long ans = 0;
        while (l < r)
        {
            int m = (l + r) / 2;
            long long t = 0, c = 0;
            for (int i = 0; i < 4; ++i)
            {
                int p = ls[u[i]], d = i < 2 ? 1 : -1;
                c += cnt[p] * d;
                t += s[p] * d;
            }
            if (t > k)
            {
                r = m;
                for (int &p : u)
                    p = ls[p];
            }
            else
            {
                ans += c;
                k -= t;
                l = m + 1;
                for (int &p : u)
                    p = rs[p];
            }
        }
        long long c = cnt[u[0]] + cnt[u[1]] - cnt[u[2]] - cnt[u[3]], t = min(c, k / l);
        cout << ans + t << ' ' << k - t * l << ' ' << (t < c ? l : 0) << '\n';
    }
}
