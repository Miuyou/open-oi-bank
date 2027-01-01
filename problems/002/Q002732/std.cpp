#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int d[N], f[18][N];
void dfs(int x, int p)
{
    d[x] = d[p] + 1;
    f[0][x] = p;
    for (int j = 1; j < 18; ++j)
        f[j][x] = f[j - 1][f[j - 1][x]];
    for (int y : v[x])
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
int w[N], cnt[N], id[N];
long long sum[N];
void work(int x)
{
    for (int y : v[x])
    {
        work(y);
        cnt[x] += cnt[y];
        id[x] ^= id[y];
        if (cnt[y] == 1)
            sum[id[y]] += w[y];
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        int p;
        scanf("%d%d", &p, &w[i]);
        v[p].push_back(i);
    }
    dfs(1, 0);
    for (int i = 1; i <= q; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        cnt[x]++;
        cnt[y]++;
        cnt[lca(x, y)] -= 2;
        id[x] ^= i;
        id[y] ^= i;
    }
    work(1);
    int ans = 1;
    for (int i = 2; i <= q; ++i)
        if (sum[i] > sum[ans])
            ans = i;
    cout << sum[ans] << " " << ans;
}
