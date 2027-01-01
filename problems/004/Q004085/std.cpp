#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, M = 300000 + 10;
int x[M], y[M], w[M], p[N], low[N], id[N], vis[N];
int main()
{
    int n, m, r;
    cin >> n >> m >> r;
    fill(low + 1, low + n + 1, INT_MAX);
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &x[i], &y[i], &w[i]);
        if (y[i] != r && w[i] < low[y[i]])
        {
            low[y[i]] = w[i];
            p[y[i]] = x[i];
        }
    }
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        id[i] = i;
        if (i != r)
            sum += low[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        int u = i;
        while (u != r && !vis[u])
        {
            vis[u] = i;
            u = p[u];
        }
        if (u == r || vis[u] != i)
            continue;
        int k = u;
        for (int j = p[u]; j != u; j = p[j])
            k = min(k, j);
        id[u] = k;
        for (int j = p[u]; j != u; j = p[j])
            id[j] = k;
    }
    cout << sum << "\n";
    for (int i = 1; i <= n; ++i)
        printf("%d%c", id[i], i == n ? '\n' : ' ');
    for (int i = 1; i <= m; ++i)
    {
        int z = y[i] == r || id[x[i]] == id[y[i]] ? -1 : w[i] - low[y[i]];
        printf("%d%c", z, i == m ? '\n' : ' ');
    }
}
