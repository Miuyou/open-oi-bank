#include <bits/stdc++.h>
using namespace std;
long long d[2010], cost[2010][2010];
int main()
{
    int n, m, q;
    long long sum = 0;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        int a[4] = {0, -1, -1, -1}, id[4] = {};
        for (int j = 1; j <= m; ++j)
        {
            int x, k = j;
            cin >> x;
            for (int t = 1; t <= 3; ++t)
                if (x > a[t])
                {
                    swap(x, a[t]);
                    swap(k, id[t]);
                }
        }
        sum += a[1];
        d[id[1]] += a[1] - a[2];
        int u = id[1], v = id[2];
        if (u > v)
            swap(u, v);
        cost[u][v] += a[2] - a[3];
    }
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        if (x > y)
            swap(x, y);
        cout << sum - d[x] - d[y] - cost[x][y] << "\n";
    }
}
