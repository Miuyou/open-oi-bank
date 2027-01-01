#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
const long long inf = 1LL << 60;
int fa[N], l[N], r[N], op[N];
long long f[N][2][2];
void setEdge(int x, int w)
{
    f[x][0][0] = 0;
    f[x][1][1] = w;
    f[x][0][1] = f[x][1][0] = -inf;
}
void up(int p)
{
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
            f[p][i][j] = -inf;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
            for (int k = 0; k + j <= 1; ++k)
                for (int t = 0; t < 2; ++t)
                {
                    long long a = f[l[p]][i][j], b = f[r[p]][k][t];
                    if (a == -inf || b == -inf)
                        continue;
                    int u = op[p] == 1 ? t : j + k;
                    f[p][i][u] = max(f[p][i][u], a + b);
                }
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        scanf("%d", &w);
        setEdge(i, w);
    }
    for (int i = n + 1; i < 2 * n; ++i)
    {
        scanf("%d%d%d", &op[i], &l[i], &r[i]);
        fa[l[i]] = fa[r[i]] = i;
        up(i);
    }
    while (q--)
    {
        int x, v;
        scanf("%d%d", &x, &v);
        setEdge(x, v);
        for (int p = fa[x]; p; p = fa[p])
            up(p);
        long long ans = 0;
        for (int i = 0; i < 2; ++i)
            for (int j = 0; j < 2; ++j)
                ans = max(ans, f[2 * n - 1][i][j]);
        printf("%lld\n", ans);
    }
}
