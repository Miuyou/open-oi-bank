#include <bits/stdc++.h>
using namespace std;
const int M = 100010, mod = 998244353;
int f[M], g[M];
int main()
{
    int n, m = 0;
    cin >> n;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        m = max(m, a);
        for (int j = 1; j <= m; ++j)
            f[j] = (f[j] + f[j - 1]) % mod;
        if (i == n)
        {
            cout << f[a];
            return 0;
        }
        g[0] = 0;
        for (int j = 1; j <= m; ++j)
            g[j] = j <= a ? f[a - j] : 0;
        copy(g, g + m + 1, f);
    }
}
