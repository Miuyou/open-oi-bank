#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 200010;
int n, m, fa[N];
struct edge
{
    int x, y, w;
} a[M];
bool cmp(edge x, edge y)
{
    return x.w < y.w;
}
int find(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = find(fa[x]);
}

int s[N], w[N], f[18][N];
long long b[N];
int main()
{
    int q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        s[i] = 1;
        cin >> b[i];
    }
    for (int i = 1; i <= m; ++i)
        cin >> a[i].x >> a[i].y >> a[i].w;
    sort(a + 1, a + m + 1, cmp);
    int tot = n;
    for (int i = 1; i <= m; ++i)
    {
        int x = find(a[i].x), y = find(a[i].y);
        if (x == y)
            continue;
        ++tot;
        fa[tot] = tot;
        fa[x] = fa[y] = f[0][x] = f[0][y] = tot;
        s[tot] = s[x] + s[y];
        b[tot] = b[x] + b[y];
        w[tot] = a[i].w;
    }
    for (int i = 1; i < 18; ++i)
        for (int x = 1; x <= tot; ++x)
            f[i][x] = f[i - 1][f[i - 1][x]];
    while (q--)
    {
        int x, k;
        cin >> x >> k;
        for (int i = 17; i >= 0; --i)
            if (f[i][x] && w[f[i][x]] <= k)
                x = f[i][x];
        cout << s[x] << " " << b[x] << "\n";
    }
}
