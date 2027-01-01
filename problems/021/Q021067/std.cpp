#include <bits/stdc++.h>
using namespace std;
const int N = 100010, D = 10, mod = 998244353;
int a[N][D], lo[N][D], hi[N][D], l[D], r[D], w[D];
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
        for (int j = 0; j < d; ++j)
            cin >> a[i][j];
    for (int j = 0; j < d; ++j)
    {
        l[j] = lo[n + 1][j] = 1000000000;
        r[j] = hi[n + 1][j] = -1000000000;
    }
    for (int i = n; i; --i)
    {
        for (int j = 0; j < d; ++j)
        {
            lo[i][j] = min(a[i][j], lo[i + 1][j]);
            hi[i][j] = max(a[i][j], hi[i + 1][j]);
        }
    }
    int ans = 1000000001;
    long long num = 0;
    for (int i = 1; i <= n; ++i)
    {
        int t = 0;
        for (int j = 0; j < d; ++j)
        {
            w[j] = max(r[j], hi[i + 1][j]) - min(l[j], lo[i + 1][j]);
            t = max(t, (w[j] + 1) / 2);
            l[j] = min(l[j], a[i][j]);
            r[j] = max(r[j], a[i][j]);
        }
        long long s = 1;
        for (int j = 0; j < d; ++j)
            s = s * (2 * t - w[j] + 1) % mod;
        if (t < ans)
        {
            ans = t;
            num = s;
        }
        else if (t == ans)
            num = (num + s) % mod;
    }
    cout << ans << " " << num << "\n";
}
