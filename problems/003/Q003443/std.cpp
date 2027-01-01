#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[1505][1505], g[1505][1505];
char s[1505], t[1505];
int main()
{
    cin >> (s + 1) >> (t + 1);
    int n = strlen(s + 1), m = strlen(t + 1);
    for (int i = 0; i <= n; ++i)
        g[i][0] = 1;
    for (int j = 0; j <= m; ++j)
        g[0][j] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int d = max(f[i - 1][j], f[i][j - 1]);
            if (s[i] == t[j])
                d = max(d, f[i - 1][j - 1] + 1);
            long long cnt = 0;
            if (f[i - 1][j] == d)
                cnt += g[i - 1][j];
            if (f[i][j - 1] == d)
                cnt += g[i][j - 1];
            if (f[i - 1][j - 1] == d)
                cnt -= g[i - 1][j - 1];
            if (s[i] == t[j] && f[i - 1][j - 1] + 1 == d)
                cnt += g[i - 1][j - 1];
            f[i][j] = d;
            g[i][j] = (cnt + mod) % mod;
        }
    }
    cout << f[n][m] << " " << g[n][m];
}
