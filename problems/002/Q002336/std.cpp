#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[2][305][45];
char s[305], t[45];
int main()
{
    int n, m, k, u = 0;
    cin >> n >> m >> k >> (t + 1);
    f[0][1][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> (s + 1);
        u ^= 1;
        for (int j = 1; j <= m; ++j)
        {
            fill(f[u][j], f[u][j] + k + 1, 0);
            for (int p = 0; p <= k; ++p)
            {
                int v = (f[u ^ 1][j][p] + f[u][j - 1][p]) % mod;
                int q = p + (p < k && s[j] == t[p + 1]);
                f[u][j][q] = (f[u][j][q] + v) % mod;
            }
        }
    }
    cout << f[u][m][k];
}
