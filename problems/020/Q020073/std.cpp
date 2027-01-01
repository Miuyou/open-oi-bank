#include <bits/stdc++.h>
using namespace std;
const int N = 6010, mod = 998244353;
int d[N], f[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> d[i];
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (d[j] <= i)
                f[i] = (f[i] + f[i - d[j]]) % mod;
        }
    }
    long long ans = 0;
    for (int i = 1; i < n; ++i)
        ans = (ans + 1LL * f[i] * f[n - i]) % mod;
    cout << ans << "\n";
}
