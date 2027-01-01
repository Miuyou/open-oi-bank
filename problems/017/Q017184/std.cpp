#include <bits/stdc++.h>
using namespace std;
const int N = 410, mod = 1000000007;
long long f[N][N], w[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    f[0][0] = 1;
    for (int j = 1; j < k; ++j)
        for (int s = j; s <= n; ++s)
            for (int d = 1; d <= s; ++d)
                f[j][s] = (f[j][s] + f[j - 1][s - d] * w[d]) % mod;
    long long ans = 0;
    for (int d = 1; d <= n; ++d)
        ans = (ans + d * w[d] % mod * f[k - 1][n - d]) % mod;
    cout << ans;
}
