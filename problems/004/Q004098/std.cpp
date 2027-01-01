#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, K = 18;
vector<int> v[N];
int d[N], f[N][K];
void dfs(int x)
{
    for (int i = 1; i < K; ++i)
        f[x][i] = f[f[x][i - 1]][i - 1];
    for (int y : v[x])
    {
        d[y] = d[x] + 1;
        dfs(y);
    }
}
int lca(int x, int y)
{
    if (d[x] < d[y])
        swap(x, y);
    for (int i = K - 1; i >= 0; --i)
    {
        if ((d[x] - d[y]) >> i & 1)
            x = f[x][i];
    }
    if (x == y)
        return x;
    for (int i = K - 1; i >= 0; --i)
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
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d", &f[i][0]);
        v[f[i][0]].push_back(i);
    }
    dfs(1);
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (d[x] % 2 || d[y] % 2)
        {
            puts("-1");
            continue;
        }
        int b = lca(x, y);
        printf("%d %d\n", b, d[x] + d[y] - 2 * d[b] + 1);
    }
}
