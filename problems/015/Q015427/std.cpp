#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int g[18][N], h[18][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> g[0][i];
    for (int i = 1; i <= n; ++i)
        cin >> h[0][i];
    for (int j = 1; (1 << j) <= n; ++j)
    {
        for (int i = 1; i <= n; ++i)
        {
            int y = g[j - 1][i];
            g[j][i] = g[j - 1][y];
            h[j][i] = max(h[j - 1][i], h[j - 1][y] - (1 << (j - 1)));
        }
    }
    while (q--)
    {
        int x, t;
        cin >> x >> t;
        int cnt = 0;
        for (int j = 17; j >= 0; --j)
        {
            int len = 1 << j;
            if (cnt + len > n || h[j][x] > t)
                continue;
            cnt += len;
            t += len;
            x = g[j][x];
        }
        if (cnt == n)
            cout << "-1 0\n";
        else
            cout << cnt << " " << x << "\n";
    }
}
