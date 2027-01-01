#include <bits/stdc++.h>
using namespace std;
const int N = 520;
long long a[N], sum[N], f[N][N], g[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[n + i] = a[i];
    }
    for (int i = 1; i <= 2 * n; ++i)
        sum[i] = sum[i - 1] + a[i];
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= 2 * n; ++l)
        {
            int r = l + len - 1;
            f[l][r] = 1LL << 60;
            for (int k = l; k < r; ++k)
            {
                long long w = max(sum[k] - sum[l - 1], sum[r] - sum[k]);
                f[l][r] = min(f[l][r], f[l][k] + f[k + 1][r] + w);
                g[l][r] = max(g[l][r], g[l][k] + g[k + 1][r] + w);
            }
        }
    }
    long long low = 1LL << 60, high = 0;
    for (int i = 1; i <= n; ++i)
    {
        low = min(low, f[i][i + n - 1]);
        high = max(high, g[i][i + n - 1]);
    }
    cout << low << " " << high;
}
