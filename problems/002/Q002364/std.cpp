#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
const int mod = 1000000007;
int f[N], g[110][N], w[110];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    f[0] = 1;
    for (int j = 1; j <= c; ++j)
    {
        for (int i = 1; i <= n; ++i)
        {
            int t = j - w[i];
            if (t < 0)
                continue;
            g[i][j] = (f[t] - g[i][t] + mod) % mod;
            f[j] = (f[j] + g[i][j]) % mod;
        }
    }
    cout << f[c];
}
