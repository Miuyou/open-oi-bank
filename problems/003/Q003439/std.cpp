#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[2005][85], g[2005][85];
int main()
{
    int n, t, k;
    cin >> n >> t >> k;
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int v;
        cin >> v;
        for (int s = 0; s < v && s <= t; ++s)
            for (int j = 1; j <= k; ++j)
                g[s][j] = 0;
        for (int s = v; s <= t; ++s)
        {
            for (int j = 1; j <= k; ++j)
                g[s][j] = (f[s - v][j - 1] + g[s - v][j]) % mod;
        }
        for (int s = v; s <= t; ++s)
        {
            for (int j = 1; j <= k; ++j)
                f[s][j] = (f[s][j] + g[s][j]) % mod;
        }
    }
    cout << f[t][k];
}
