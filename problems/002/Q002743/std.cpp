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
void init(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        int p;
        scanf("%d", &p);
        v[p].push_back(i);
    }
    dfs(1, 0);
}
long long a[N], b[N], ans;
void work(int x)
{
    for (int y : v[x])
    {
        work(y);
        a[x] += a[y];
        b[x] += b[y];
    }
    ans += a[x] * (a[x] - 1) / 2 - b[x] * (b[x] - 1) / 2;
}
int main()
{
    int n, q;
    cin >> n >> q;
    init(n);
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        int z = lca(x, y);
        a[x]++;
        a[y]++;
        a[z]--;
        a[f[0][z]]--;
        b[x]++;
        b[y]++;
        b[z] -= 2;
    }
    work(1);
    cout << ans;
}
