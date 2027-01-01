#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[2][105][305], h[505];
int main()
{
    int n, k, v = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> h[i];
        v = max(v, h[i]);
    }
    f[0][0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a = (i - 1) & 1, b = i & 1;
        for (int j = 0; j <= k; ++j)
        {
            long long sum = 0;
            for (int x = 0; x <= v; ++x)
            {
                long long ways = 1LL * f[a][j][x] * min(x, h[i]);
                if (x <= h[i])
                    ways += sum;
                f[b][j][x] = ways % mod;
                if (j)
                    sum += f[a][j - 1][x];
            }
        }
    }
    long long ans = 0;
    for (int x = 1; x <= v; ++x)
        ans += f[n & 1][k][x];
    cout << ans % mod;
}
