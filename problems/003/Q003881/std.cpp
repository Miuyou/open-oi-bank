#include <bits/stdc++.h>
using namespace std;
const int N = 2405;
long long f[N][N], s[N], t[N];
int p[N], a[N];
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
    {
        s[i] = s[i - 1] + a[i];
        t[i] = t[i - 1] + 1LL * a[i] * a[i];
        p[i] = i;
    }
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= 2 * n; ++l)
        {
            int r = l + len - 1;
            long long best = 1LL << 60;
            for (int k = p[l]; k <= p[l + 1] && k < r; ++k)
            {
                long long v = f[l][k] + f[k + 1][r];
                if (v < best)
                    best = v, p[l] = k;
            }
            long long w = s[r] - s[l - 1];
            f[l][r] = best + (w * w - t[r] + t[l - 1]) / 2;
        }
    }
    long long ans = 1LL << 60;
    for (int l = 1; l <= n; ++l)
        ans = min(ans, f[l][l + n - 1]);
    cout << ans;
}
