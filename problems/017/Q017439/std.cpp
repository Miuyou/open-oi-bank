#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 998244353;
int f[N], g[N], c[N];
int get(int len, int h)
{
    if (h < 0)
        return 0;
    for (int j = 0; j <= h; ++j)
        f[j] = 0;
    f[0] = 1;
    for (int i = 1; i <= len; ++i)
    {
        for (int j = 0; j <= h; ++j)
        {
            int x = j ? f[j - 1] : 0, y = j < h ? f[j + 1] : 0;
            g[j] = (x + y) % mod;
        }
        copy(g, g + h + 1, f);
    }
    return f[0];
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    int len = n - m;
    c[0] = 1;
    for (int i = 1; i <= len + 1; ++i)
        for (int j = min(m, i); j >= 1; --j)
            c[j] = (c[j] + c[j - 1]) % mod;
    int x = get(len, k), y = get(len, k - 1);
    cout << 1LL * (x - y + mod) % mod * c[m] % mod;
}
