#include <bits/stdc++.h>
using namespace std;
int a[200010][11], id[200010], p[500010], key[11], cnt;
bool vis[11];
bool cmp(int u, int v)
{
    for (int i = 1; i <= cnt; ++i)
    {
        int c = abs(key[i]);
        if (a[u][c] == a[v][c])
            continue;
        if (key[i] > 0)
            return a[u][c] < a[v][c];
        return a[u][c] > a[v][c];
    }
    return u < v;
}
int main()
{
    int n, k, q;
    cin >> n >> k >> q;
    for (int i = 1; i <= n; ++i)
    {
        id[i] = i;
        for (int j = 1; j <= k; ++j)
            scanf("%d", &a[i][j]);
    }
    for (int i = 1; i <= q; ++i)
        scanf("%d", &p[i]);
    for (int i = q; i >= 1; --i)
    {
        int c = abs(p[i]);
        if (!vis[c])
        {
            key[++cnt] = p[i];
            vis[c] = true;
        }
    }
    sort(id + 1, id + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
        printf("%d%c", id[i], i == n ? '\n' : ' ');
}
