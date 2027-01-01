#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 20, mod = 998244353;
int a[21], b[21], f[N];
long long v[N];
int main()
{
    int n, h;
    cin >> n >> h;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    int lim = 1 << n, ans = 0;
    for (int s = 1; s < lim; ++s)
        v[s] = v[s & (s - 1)] + a[__builtin_ctz(s) + 1];
    f[0] = 1;
    for (int s = 0; s < lim; ++s)
    {
        if (!f[s])
            continue;
        for (int i = 1; i <= n; ++i)
        {
            int w = 1 << (i - 1);
            if (s & w)
                continue;
            int t = s | w;
            if (v[t] == b[i])
                ans = (ans + f[s]) % mod;
            else if (abs(v[t]) > h)
                continue;
            else if (t == lim - 1)
            {
                if (v[t] >= 0)
                    ans = (ans + f[s]) % mod;
            }
            else
                f[t] = (f[t] + f[s]) % mod;
        }
    }
    cout << ans;
}
