#include <bits/stdc++.h>
using namespace std;
const int N = 240 * 2 + 10;
const long long INF = 1LL << 60;
int a[N];
long long sum[N], f[N][N];

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i + n] = a[i];
    }
    for (int i = 1; i <= 2 * n; ++i)
        sum[i] = sum[i - 1] + a[i];
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1, r = len; r <= 2 * n; ++l, ++r)
        {
            f[l][r] = INF;
            for (int k = l; k < r; ++k)
            {
                long long x = sum[k] - sum[l - 1], y = sum[r] - sum[k];
                f[l][r] = min(f[l][r], f[l][k] + f[k + 1][r] + abs(x - y));
            }
        }
    }
    long long ans = INF;
    for (int l = 1; l <= n; ++l)
        ans = min(ans, f[l][l + n - 1]);
    cout << ans << '\n';
}
