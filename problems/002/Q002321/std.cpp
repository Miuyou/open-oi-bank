#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
const int mod = 1000000007;
int f[N][N], g[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    f[0][1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 1; j <= m; ++j)
        {
            if (s[j - 1] == '#')
                continue;
            int x = (f[i - 1][j] + f[i][j - 1]) % mod;
            if (s[j - 1] == 'T')
                g[i][j] = x;
            else
            {
                f[i][j] = x;
                g[i][j] = (g[i - 1][j] + g[i][j - 1]) % mod;
            }
        }
    }
    cout << g[n][m];
}
