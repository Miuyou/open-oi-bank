#include <bits/stdc++.h>
using namespace std;
const int N = 100010, mod = 1000000007;
int n, l[N], r[N], f[N][2], d[N][2];
void add(int x, int y, int p, int z)
{
    y = min(y, n);
    if (x > y)
        return;
    d[x][p] = (d[x][p] + z) % mod;
    d[y + 1][p] = (d[y + 1][p] + mod - z) % mod;
}
int main()
{
    int k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    f[1][0] = 1;
    for (int t = 2; t <= k; ++t)
    {
        for (int i = 1; i <= n + 1; ++i)
            d[i][0] = d[i][1] = 0;
        for (int i = 1; i < n; ++i)
        {
            for (int p = 0; p < 2; ++p)
            {
                add(i + 1, i + l[i], p, f[i][p]);
                add(i + l[i] + 1, i + r[i], 1 - p, f[i][p]);
            }
        }
        for (int i = 1; i <= n; ++i)
        {
            for (int p = 0; p < 2; ++p)
                f[i][p] = (f[i - 1][p] + d[i][p]) % mod;
        }
    }
    cout << f[n][1];
}
