#include <bits/stdc++.h>
using namespace std;
const int N = 1205;
const long long inf = 1LL << 60;
int x[N], sum[N];
long long f[N][N], g[N][N];
int main()
{
    int n, s, a, b;
    cin >> n >> s >> a >> b;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> sum[i];
        sum[i] += sum[i - 1];
    }
    for (int len = 2; len <= n; ++len)
    {
        for (int l = max(1, s - len + 1); l <= s && l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            f[l][r] = g[l][r] = inf;
            if (l < s)
            {
                long long w = sum[n] - sum[r] + sum[l];
                f[l][r] = min(f[l + 1][r] + w * a * (x[l + 1] - x[l]), g[l + 1][r] + w * a * (x[r] - x[l]));
            }
            if (r > s)
            {
                long long w = sum[n] - sum[r - 1] + sum[l - 1];
                g[l][r] = min(f[l][r - 1] + w * b * (x[r] - x[l]), g[l][r - 1] + w * b * (x[r] - x[r - 1]));
            }
        }
    }
    cout << min(f[1][n], g[1][n]);
}
