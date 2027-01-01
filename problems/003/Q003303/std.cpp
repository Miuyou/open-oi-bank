#include <bits/stdc++.h>
using namespace std;
const int N = 310;
const int mod = 1000000007;
bool ban[N][N];
int f[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        for (int l = 1; l <= n; ++l)
        {
            for (int r = l + 1; r <= n; ++r)
            {
                if ((l < u && u < r && r < v) || (u < l && l < v && v < r))
                    ban[l][r] = true;
            }
        }
    }
    for (int i = 1; i < n; ++i)
        f[i][i + 1] = 1;
    for (int len = 2; len < n; ++len)
    {
        for (int l = 1; l + len <= n; ++l)
        {
            int r = l + len;
            if (ban[l][r])
                continue;
            for (int k = l + 1; k < r; ++k)
                f[l][r] = (f[l][r] + 1LL * f[l][k] * f[k][r]) % mod;
        }
    }
    cout << f[1][n];
}
