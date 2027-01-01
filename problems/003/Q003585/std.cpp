#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int f[N][19], dep[N], topv[N];
long long sum[N];
int jump(int x, int k)
{
    if (k >= dep[x])
        return 0;
    for (int j = 0; j < 19; ++j)
    {
        if (k >> j & 1)
            x = f[x][j];
    }
    return x;
}
int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    x = jump(x, dep[x] - dep[y]);
    if (x == y)
        return x;
    for (int i = 18; i >= 0; --i)
    {
        if (f[x][i] != f[y][i])
        {
            x = f[x][i];
            y = f[y][i];
        }
    }
    return f[x][0];
}
int main()
{
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op, v, x;
        scanf("%d%d%d", &op, &v, &x);
        int p = topv[v];
        if (op == 1)
        {
            topv[i] = i;
            dep[i] = dep[p] + 1;
            sum[i] = sum[p] + x;
            f[i][0] = p;
            for (int j = 1; j < 19; ++j)
                f[i][j] = f[f[i][j - 1]][j - 1];
        }
        if (op == 2)
            topv[i] = jump(p, x);
        if (op == 3)
        {
            int t = lca(p, topv[x]);
            printf("%d %lld\n", dep[t], sum[t]);
            topv[i] = p;
        }
    }
}
