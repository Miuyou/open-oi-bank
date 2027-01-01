#include <bits/stdc++.h>
using namespace std;
const int N = 20010, mod = 998244353;
int x[N], a[N], f[N];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> a[i];
        m = max(m, a[i]);
    }
    int ans = 0;
    f[0] = 1;
    for (int r = 1; r <= m; ++r)
    {
        int p = 0;
        for (int i = 1; i <= n; ++i)
        {
            while (p + 1 < i && x[p + 1] < x[i] - 2 * r)
                ++p;
            f[i] = f[i - 1];
            if (a[i] >= r)
                f[i] = (f[i] + f[p]) % mod;
        }
        ans = (ans + f[n] - 1) % mod;
        if (ans < 0)
            ans += mod;
    }
    cout << ans;
}
