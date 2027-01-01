#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int a[N], f[N][2];
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = 0;
    f[0][0] = 1;
    for (int b = 0; b < 30; ++b)
    {
        for (int i = 1; i <= n; ++i)
        {
            int x = (a[i] >> b) & 1, j = max(0, i - d);
            f[i][0] = (f[i - 1][0] + f[j][x]) % mod;
            f[i][1] = (f[i - 1][1] + f[j][1 - x]) % mod;
        }
        ans = (ans + (1LL << b) * f[n][1]) % mod;
    }
    cout << ans;
}
