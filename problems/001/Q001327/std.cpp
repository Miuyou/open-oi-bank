#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int a[16], w[16], f[1 << 16][16];
long long sum[1 << 16];

int main()
{
    int n, m = 1;
    long long total = 0;
    cin >> n;
    for (int i = 0; i < n; ++i)
    {
        int s, x, t, y;
        cin >> s >> x >> t >> y;
        a[i] = max(x, y);
        w[i] = (max(s, t) + a[i] - 1) / a[i] * a[i];
        m = max(m, a[i]);
        total += w[i];
    }
    int r = (m - total % m) % m, all = (1 << n) - 1;
    f[0][0] = 1;
    for (int mask = 0; mask < all; ++mask)
    {
        for (int i = 0; i < n; ++i)
            if (!(mask >> i & 1))
            {
                int to = mask | (1 << i);
                sum[to] = sum[mask] + w[i];
                for (int p = 0; p <= r; ++p)
                {
                    int q = p + (a[i] - (sum[mask] + p) % a[i]) % a[i];
                    if (q <= r)
                        f[to][q] = (f[to][q] + f[mask][p]) % mod;
                }
            }
    }
    int ans = 0;
    for (int p = 0; p <= r; ++p)
        ans = (ans + f[all][p]) % mod;
    cout << total + r << ' ' << ans;
}
