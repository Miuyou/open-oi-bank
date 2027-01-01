#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int f[18][N], d[N], s[N], a[N];
long long b[N], save[N], sum;
void dfs(int x, int fa)
{
    f[0][x] = fa;
    d[x] = d[fa] + 1;
    for (int j = 1; j < 18; ++j)
        f[j][x] = f[j - 1][f[j - 1][x]];
    for (auto y : v[x])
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
    {
        if (f[i][x] != f[i][y])
        {
            x = f[i][x];
            y = f[i][y];
        }
    }
    return f[0][x];
}
void work(int x)
{
    for (auto y : v[x])
    {
        work(y);
        s[x] += s[y];
        long long w = 1LL * s[y] * a[y];
        sum += w;
        save[y] = max(0LL, w - b[y]);
    }
}
int main()
{
    int n, q, k;
    cin >> n >> q >> k;
    for (int i = 2; i <= n; ++i)
    {
        int p;
        scanf("%d%d%lld", &p, &a[i], &b[i]);
        v[p].push_back(i);
    }
    dfs(1, 0);
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        s[x]++;
        s[y]++;
        s[lca(x, y)] -= 2;
    }
    work(1);
    sort(save + 2, save + n + 1, greater<long long>());
    for (int i = 2; i <= k + 1; ++i)
        sum -= save[i];
    cout << sum;
}
