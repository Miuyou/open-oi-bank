#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int d[N], s[N], f[18][N];
char a[N];
void dfs(int x, int fa)
{
    d[x] = d[fa] + 1;
    s[x] = s[fa] + (a[x] == '1');
    f[0][x] = fa;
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
int get(int x, int k)
{
    int t = s[x] - k + 1;
    for (int i = 17; i >= 0; --i)
        if (s[f[i][x]] >= t)
            x = f[i][x];
    return x;
}
int main()
{
    int n, q;
    cin >> n >> q >> (a + 1);
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p;
        v[p].push_back(i);
    }
    dfs(1, 0);
    while (q--)
    {
        int x, y, k;
        scanf("%d%d%d", &x, &y, &k);
        int z = lca(x, y);
        int left = s[x] - s[f[0][z]], cnt = left + s[y] - s[z];
        if (k > cnt)
            puts("-1");
        else if (k <= left)
            printf("%d\n", get(x, k));
        else
            printf("%d\n", get(y, cnt - k + 1));
    }
}
