#include <bits/stdc++.h>
using namespace std;
const int N = 1500 + 10, mod = 1000000007;
int f[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        long long sum = f[i - 1][0];
        for (int j = 1; j <= m; ++j)
        {
            long long x = (1LL * j * f[i - 1][j] + sum) % mod;
            sum = (sum + f[i - 1][j]) % mod;
            if (l <= j && j <= r)
                f[i][j] = x;
        }
    }
    int ans = 0;
    for (int j = 1; j <= m; ++j)
        ans = (ans + f[n][j]) % mod;
    cout << ans << '\n';
}
