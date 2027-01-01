#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int d[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        ++d[x];
    }
    long long size[3] = {m, n + m, 1LL * n * n};
    while (q--)
    {
        int k;
        long long s, t, cost[3] = {};
        cin >> k >> s >> t;
        while (k--)
        {
            int x, y;
            long long a;
            cin >> a >> x >> y;
            cost[0] += a * m;
            if (!x)
            {
                cost[1] += a * size[1];
                cost[2] += a * size[2];
            }
            else
            {
                cost[1] += a * (1 + d[x]);
                cost[2] += a * (y ? 1 : n);
            }
        }
        for (int i = 0; i < 3; ++i)
        {
            if (size[i] > s || cost[i] > t)
                cost[i] = -1;
            cout << cost[i] << (i == 2 ? '\n' : ' ');
        }
    }
}
