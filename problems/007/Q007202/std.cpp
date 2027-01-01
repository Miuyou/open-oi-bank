#include <bits/stdc++.h>
using namespace std;
const int N = 100005, mod = 998244353;
int n, m, p[N], f[N][31];
string s, t;
int main()
{
    cin >> n >> m >> s >> t;
    long long ans = 0;
    for (int i = 2; i <= n; ++i)
        cin >> p[i];
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 0; j <= m; ++j)
            f[i][j] = f[p[i]][j];
        for (int j = 1; j <= m; ++j)
            if (s[i - 1] == t[j - 1])
            {
                f[i][j] = (f[i][j] + f[p[i]][j - 1]) % mod;
                if (j == m)
                    ans += f[p[i]][j - 1];
            }
        ans %= mod;
    }
    cout << ans << '\n';
}
