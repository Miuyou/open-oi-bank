#include <bits/stdc++.h>
using namespace std;
const int N = 1510, mod = 998244353;
int f[N][3], g[N][3];
int main()
{
    int n, k;
    string s;
    cin >> n >> k >> s;
    f[0][2] = 1;
    for (char ch : s)
    {
        for (int j = 0; j <= k; ++j)
            for (int c = 0; c < 3; ++c)
                g[j][c] = 0;
        for (int j = 0; j <= k; ++j)
        {
            for (int c = 0; c < 3; ++c)
            {
                for (int x = 0; x <= 1; ++x)
                {
                    if (ch != '?' && ch != '0' + x)
                        continue;
                    int u = j + (c == x), v = c == x ? 2 : x;
                    if (u <= k)
                        g[u][v] = (g[u][v] + f[j][c]) % mod;
                }
            }
        }
        for (int j = 0; j <= k; ++j)
            for (int c = 0; c < 3; ++c)
                f[j][c] = g[j][c];
    }
    int ans = 0;
    for (int c = 0; c < 3; ++c)
        ans = (ans + f[k][c]) % mod;
    cout << ans;
}
