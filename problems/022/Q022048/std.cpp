#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
const int mod = 1000000007;
int a[N], b[N], f[N], g[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 1; j <= m; ++j)
        {
            if (s[j - 1] == '1')
            {
                a[i] ^= 1;
                b[j] ^= 1;
            }
        }
    }
    int r = accumulate(a + 1, a + n + 1, 0), c = accumulate(b + 1, b + m + 1, 0);
    if (r < c)
    {
        swap(n, m);
        swap(r, c);
    }
    f[c] = 1;
    for (int i = 1; i <= r; ++i)
    {
        fill(g, g + m + 1, 0);
        for (int j = 0; j <= m; ++j)
        {
            if (j)
                g[j - 1] = (g[j - 1] + 1LL * j * f[j]) % mod;
            if (j < m)
                g[j + 1] = (g[j + 1] + 1LL * (m - j) * f[j]) % mod;
        }
        copy(g, g + m + 1, f);
    }
    cout << r << " " << f[0];
}
