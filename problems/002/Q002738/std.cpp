#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int f[18][N], d[N], l[N], r[N], a[N], b[N], t[N], tot, n;
char s[N];
void dfs(int x, int fa)
{
    l[x] = ++tot;
    d[x] = d[fa] + 1;
    b[x] = b[fa] ^ a[x];
    f[0][x] = fa;
    for (int j = 1; j < 18; ++j)
        f[j][x] = f[j - 1][f[j - 1][x]];
    for (auto y : v[x])
        dfs(y, x);
    r[x] = tot;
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
void add(int x, int w)
{
    for (; x <= n; x += x & -x)
        t[x] ^= w;
}
int get(int x)
{
    int res = b[x];
    for (int i = l[x]; i; i -= i & -i)
        res ^= t[i];
    return res;
}
int main()
{
    int q;
    cin >> n >> q >> (s + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = 1 << (s[i] - 'a');
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p;
        v[p].push_back(i);
    }
    dfs(1, 0);
    while (q--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            char c;
            scanf(" %c", &c);
            int w = 1 << (c - 'a');
            add(l[x], a[x] ^ w);
            add(r[x] + 1, a[x] ^ w);
            a[x] = w;
        }
        else
        {
            int y;
            scanf("%d", &y);
            int z = lca(x, y);
            int mask = get(x) ^ get(y) ^ a[z];
            printf("%d\n", max(1, __builtin_popcount(mask)));
        }
    }
}
