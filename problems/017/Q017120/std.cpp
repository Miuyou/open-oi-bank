#include <bits/stdc++.h>
using namespace std;
const int N = 2010, mod = 1000000007;
int a[N], f[N][N], g[N][N];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        for (int j = i - 1; j >= 1; j -= 2)
        {
            int d = a[i] - a[j] + 1000;
            f[i][d] = (f[i][d] + 1 + g[j][d]) % mod;
            g[i][d] = (g[i][d] + f[j][d]) % mod;
            ans = (ans + g[j][d]) % mod;
        }
    }
    cout << ans;
}
