#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[3][3], g[3][3];
int main()
{
    int n;
    cin >> n;
    for (auto &row : f)
        fill(row, row + 3, -inf);
    f[2][2] = 0;
    while (n--)
    {
        int a[3], b[3];
        for (int &x : a)
            cin >> x;
        for (int &x : b)
            cin >> x;
        for (auto &row : g)
            fill(row, row + 3, -inf);
        for (int x = 0; x <= 2; ++x)
        {
            for (int y = 0; y <= 2; ++y)
            {
                if (f[x][y] == -inf)
                    continue;
                int u = min(2, x + 1), v = min(2, y + 1);
                g[u][v] = max(g[u][v], f[x][y]);
                g[0][v] = max(g[0][v], f[x][y] + a[x]);
                g[u][0] = max(g[u][0], f[x][y] + b[y]);
            }
        }
        for (int i = 0; i <= 2; ++i)
            copy(g[i], g[i] + 3, f[i]);
    }
    long long ans = 0;
    for (auto &row : f)
        for (long long v : row)
            ans = max(ans, v);
    cout << ans;
}
