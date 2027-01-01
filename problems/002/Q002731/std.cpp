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
int dis(int x, int y)
{
    return d[x] + d[y] - 2 * d[lca(x, y)];
}
long long ways(int x, long long k)
{
    if (x > k)
        return 0;
    return (k - x) / 2 + 1;
}
int main()
{
    int n, q;
    cin >> n >> q;
    init(n);
    while (q--)
    {
        int s, t, x, y;
        long long k;
        scanf("%d%d%d%d%lld", &s, &t, &x, &y, &k);
        int a = dis(s, t), b = dis(s, x) + 1 + dis(y, t);
        if (a % 2 == b % 2)
            printf("%lld\n", ways(min(a, b), k));
        else
            printf("%lld\n", ways(a, k) + ways(b, k));
    }
}
