#include <bits/stdc++.h>
using namespace std;
const int N = 90;
long long a[2 * N], sum[2 * N], f[N][12];
int main()
{
    int n, k, t;
    cin >> n >> k >> t;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[n + i] = a[i];
    }
    for (int i = 1; i <= 2 * n; ++i)
        sum[i] = sum[i - 1] + a[i];
    long long ans = 1LL << 60;
    for (int s = 1; s <= n; ++s)
    {
        for (int i = 0; i <= n; ++i)
            fill(f[i], f[i] + k + 1, 1LL << 60);
        f[0][0] = 0;
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= min(k, i); ++j)
            {
                for (int h = j - 1; h < i; ++h)
                {
                    long long len = sum[s + i - 1] - sum[s + h - 1];
                    f[i][j] = min(f[i][j], max(f[h][j - 1], abs(len - t)));
                }
            }
        }
        ans = min(ans, f[n][k]);
    }
    cout << ans;
}
