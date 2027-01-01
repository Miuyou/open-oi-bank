#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int l[N], r[N], id[N], f[18][N], tot, mn[N * 2], mx[N * 2];
void dfs(int x, int p)
{
    id[l[x] = ++tot] = x;
    f[0][x] = p;
    for (int j = 1; j < 18; ++j)
        f[j][x] = f[j - 1][f[j - 1][x]];
    for (auto y : v[x])
        dfs(y, x);
    r[x] = tot;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p;
        v[p].push_back(i);
    }
    dfs(1, 0);
    for (int i = 1; i <= n; ++i)
        mn[n + i - 1] = mx[n + i - 1] = l[i];
    for (int i = n - 1; i; --i)
    {
        mn[i] = min(mn[i * 2], mn[i * 2 + 1]);
        mx[i] = max(mx[i * 2], mx[i * 2 + 1]);
    }
    while (q--)
    {
        int a, b, x = n, y = 1;
        scanf("%d%d", &a, &b);
        for (a += n - 1, b += n; a < b; a /= 2, b /= 2)
        {
            if (a & 1)
            {
                x = min(x, mn[a]);
                y = max(y, mx[a++]);
            }
            if (b & 1)
            {
                --b;
                x = min(x, mn[b]);
                y = max(y, mx[b]);
            }
        }
        int u = id[x];
        if (r[u] < y)
        {
            for (int j = 17; j >= 0; --j)
            {
                int t = f[j][u];
                if (t && r[t] < y)
                    u = t;
            }
            u = f[0][u];
        }
        printf("%d\n", u);
    }
}
