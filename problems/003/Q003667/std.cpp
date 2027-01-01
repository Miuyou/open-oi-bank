#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
const int M = 42000 + 10;
int x[M], y[M], w[M], tot;
long long d[N];
void add(int u, int v, int z)
{
    x[++tot] = u;
    y[tot] = v;
    w[tot] = z;
}
int main()
{
    int n, m, k, c;
    cin >> n >> m >> k >> c;
    for (int i = 1; i <= n; ++i)
    {
        add(0, i, c);
        add(i, 0, 0);
    }
    for (int j = 1; j <= m; ++j)
    {
        add(0, n + j, 0);
        add(n + j, 0, c);
    }
    for (int i = 1; i <= k; ++i)
    {
        int u, v, l, h;
        cin >> u >> v >> l >> h;
        add(n + v, u, h);
        add(u, n + v, -l);
    }
    for (int i = 0; i <= n + m; ++i)
    {
        bool ok = true;
        for (int j = 1; j <= tot; ++j)
        {
            if (d[y[j]] <= d[x[j]] + w[j])
                continue;
            d[y[j]] = d[x[j]] + w[j];
            ok = false;
        }
        if (ok)
            break;
        if (i == n + m)
        {
            cout << "NO";
            return 0;
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << d[i] - d[0] << (i == n ? '\n' : ' ');
    for (int i = 1; i <= m; ++i)
        cout << d[0] - d[n + i] << (i == m ? '\n' : ' ');
}
