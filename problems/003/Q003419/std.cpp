#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[1005][2], g[1005][2];
char s[10005];
int main()
{
    int n, k;
    cin >> n >> k >> s;
    f[0][0] = 1;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j <= k; ++j)
        {
            g[j][0] = g[j][1] = 0;
            if (s[i] != '1')
                g[j][0] = (f[j][0] + f[j][1]) % mod;
            if (s[i] != '0')
            {
                g[j][1] = f[j][1];
                if (j)
                    g[j][1] = (g[j][1] + f[j - 1][0]) % mod;
            }
        }
        for (int j = 0; j <= k; ++j)
        {
            f[j][0] = g[j][0];
            f[j][1] = g[j][1];
        }
    }
    cout << (f[k][0] + f[k][1]) % mod;
}
