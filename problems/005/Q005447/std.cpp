#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];
int a[N], b[N];
void read()
{
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        a[i] = x;
        b[i] = y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
}

int f[18][N], d[N];
void dfs(int x, int fa)
{
    d[x] = d[fa] + 1;
    f[0][x] = fa;
    for (int i = 1; i < 18; ++i)
        f[i][x] = f[i - 1][f[i - 1][x]];
    for (int y : v[x])
        if (y != fa)
            dfs(y, x);
}
int lca(int x, int y)
{
    if (d[x] < d[y])
        swap(x, y);
    for (int i = 17; i >= 0; --i)
        if (d[f[i][x]] >= d[y])
            x = f[i][x];
    if (x == y)
        return x;
    for (int i = 17; i >= 0; --i)
        if (f[i][x] != f[i][y])
        {
            x = f[i][x];
            y = f[i][y];
        }
    return f[0][x];
}

long long s[N], t[N];
void work(int x)
{
    for (int y : v[x])
        if (y != f[0][x])
        {
            work(y);
            s[x] += s[y];
            t[x] += t[y];
        }
}
int main()
{
    int q;
    cin >> n >> q;
    read();
    dfs(1, 0);
    while (q--)
    {
        int x, y, w;
        cin >> x >> y >> w;
        int z = lca(x, y);
        s[x] += w;
        s[y] += w;
        s[z] -= w;
        s[f[0][z]] -= w;
        t[x] += w;
        t[y] += w;
        t[z] -= 2LL * w;
    }
    work(1);
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", s[i], i == n ? '\n' : ' ');
    for (int i = 1; i < n; ++i)
        printf("%lld\n", t[d[a[i]] > d[b[i]] ? a[i] : b[i]]);
}
