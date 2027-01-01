#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 20;
const int mod = 1000000007;
const long long inf = 1LL << 60;
int c[20][20], g[N];
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            cin >> c[i][j];
    int all = (1 << n) - 1;
    fill(f + 1, f + all + 1, inf);
    g[0] = 1;
    for (int s = 0; s < all; ++s)
    {
        if (f[s] == inf)
            continue;
        int i = __builtin_popcount(s);
        for (int j = 0; j < n; ++j)
        {
            if ((s >> j & 1) || c[i][j] < 0)
                continue;
            int t = s | (1 << j);
            long long w = f[s] + c[i][j];
            if (w < f[t])
            {
                f[t] = w;
                g[t] = g[s];
            }
            else if (w == f[t])
                g[t] = (g[t] + g[s]) % mod;
        }
    }
    if (f[all] == inf)
        cout << "-1 0";
    else
        cout << f[all] << " " << g[all];
}
