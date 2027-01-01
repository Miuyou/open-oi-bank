#include <bits/stdc++.h>
using namespace std;
const int N = 410, mod = 998244353;
int f[N][N], g[N][N], a[N];
int main()
{
    int n, m;
    string s;
    cin >> n >> m >> s;
    for (int i = 1; i <= m; ++i)
        cin >> a[i];
    f[0][0] = 1;
    for (int i = m; i >= 1; --i)
    {
        bool rev = s[i - 1] == 'R';
        for (int r = 0; r <= n; ++r)
        {
            int sum = 0;
            for (int x = 0; x + r <= n; ++x)
            {
                int z = rev ? f[r][x] : f[x][r];
                sum = (sum + z) % mod;
                if (rev)
                    g[r][x] = x <= a[i] ? sum : z;
                else
                    g[x][r] = x <= a[i] ? sum : z;
            }
        }
        for (int l = 0; l <= n; ++l)
            for (int r = 0; l + r <= n; ++r)
                f[l][r] = g[l][r];
    }
    int ans = 0;
    for (int l = 0; l <= n; ++l)
        for (int r = 0; l + r <= n; ++r)
            ans = (ans + f[l][r]) % mod;
    cout << ans;
}
