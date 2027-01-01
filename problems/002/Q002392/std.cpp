#include <bits/stdc++.h>
using namespace std;
const int N = 1505;
const int mod = 1000000007;
long long f[N][N], w[3];
int g[N][N];
char s[N];
int main()
{
    cin >> (s + 1) >> w[0] >> w[1] >> w[2];
    int n = strlen(s + 1);
    for (int i = 1; i <= n; ++i)
        g[i][i] = g[i][i - 1] = 1;
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            if (s[l] == s[r])
            {
                f[l][r] = f[l + 1][r - 1];
                g[l][r] = g[l + 1][r - 1];
            }
            else
            {
                long long x = f[l + 1][r] + w[s[l] - 'A'];
                long long y = f[l][r - 1] + w[s[r] - 'A'];
                f[l][r] = min(x, y);
                if (x <= y)
                    g[l][r] = g[l + 1][r];
                if (x >= y)
                    g[l][r] = (g[l][r] + g[l][r - 1]) % mod;
            }
        }
    }
    cout << f[1][n] << " " << g[1][n];
}
