#include <bits/stdc++.h>
using namespace std;
const int N = 75, mod = 1000000007;
int a[N], b[N], f[2][N][2 * N];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    for (int d = 1; d <= n + 1; ++d)
    {
        for (int j = 0; j < d; ++j)
            fill(f[0][j], f[0][j] + 2 * d, 0);
        f[0][0][0] = 1;
        for (int i = 1; i <= n; ++i)
        {
            int t = i % 2;
            for (int j = 0; j < d; ++j)
                copy(f[1 - t][j], f[1 - t][j] + 2 * d, f[t][j]);
            for (int j = 0; j + b[i] < d; ++j)
                for (int r = 0; r < 2 * d; ++r)
                {
                    int x = j + b[i], y = (r + a[i]) % (2 * d);
                    f[t][x][y] = (f[t][x][y] + f[1 - t][j][r]) % mod;
                }
        }
        ans = (ans + f[n % 2][d - 1][d]) % mod;
    }
    cout << ans;
}
