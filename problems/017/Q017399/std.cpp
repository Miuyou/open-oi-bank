#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 998244353;
long long f[N], g[N];
void add(int j, long long x)
{
    g[j] = (g[j] + x) % mod;
}
int main()
{
    int n, m, k;
    string s;
    cin >> n >> m >> k >> s;
    f[0] = 1;
    for (char c : s)
    {
        for (int j = 0; j <= n; ++j)
            g[j] = 0;
        for (int j = 0; j <= n; ++j)
        {
            int d = n - j;
            if (c == 'T')
            {
                if (j >= 2)
                    add(j - 2, f[j] * j * (j - 1));
                if (d >= 2)
                    add(j + 2, f[j] * d * (d - 1));
                add(j, f[j] * 2 * j * d);
            }
            else
            {
                if (j && d)
                {
                    add(j - 1, f[j] * j * d);
                    add(j + 1, f[j] * j * d);
                }
                add(j, f[j] * (j * (j - 1) + d * (d - 1)));
            }
        }
        copy(g, g + n + 1, f);
    }
    cout << f[k];
}
