#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int p[N], nxt[N], a[N], pos[N], f[18][N], ans[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &p[i]);
    p[n + 1] = p[1];
    for (int i = 1; i <= n; ++i)
    {
        nxt[p[i]] = p[i + 1];
        pos[i] = m + 1;
    }
    for (int i = 1; i <= m; ++i)
        scanf("%d", &a[i]);
    for (int i = m; i; --i)
    {
        f[0][i] = pos[nxt[a[i]]];
        pos[a[i]] = i;
    }
    f[0][m + 1] = m + 1;
    for (int j = 1; (1 << j) < n; ++j)
    {
        for (int i = 1; i <= m + 1; ++i)
            f[j][i] = f[j - 1][f[j - 1][i]];
    }
    ans[m + 1] = m + 1;
    for (int i = m; i; --i)
    {
        int x = i;
        for (int j = 0; (1 << j) < n; ++j)
        {
            if ((n - 1) >> j & 1)
                x = f[j][x];
        }
        ans[i] = min(ans[i + 1], x);
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%d\n", ans[l] <= r ? ans[l] : -1);
    }
}
