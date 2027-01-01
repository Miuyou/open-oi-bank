#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int c[200010], f[5010], s[5010];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++c[x];
        m = max(m, x);
    }
    int k = n / 2;
    f[0] = 1;
    for (int p = 2; p <= m; ++p)
        if (c[p])
        {
            s[0] = f[0];
            for (int i = 1; i <= k; ++i)
                s[i] = (s[i - 1] + f[i]) % mod;
            for (int i = 0; i <= k; ++i)
                f[i] = (s[i] - (i > c[p] ? s[i - c[p] - 1] : 0) + mod) % mod;
        }
    cout << f[k];
}
