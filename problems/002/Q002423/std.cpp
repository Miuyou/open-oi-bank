#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
const int mod = 1000000007;
int a[510], f[N][3], g[N][3];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    sort(a + 1, a + n + 1, greater<int>());
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 0; j <= c; ++j)
        {
            for (int r = 0; r < 3; ++r)
            {
                int x = f[j][r], w = r == 0 ? 0 : a[i];
                if (j >= w)
                    x = (x + f[j - w][(r + 2) % 3]) % mod;
                g[j][r] = x;
            }
        }
        for (int j = 0; j <= c; ++j)
        {
            for (int r = 0; r < 3; ++r)
                f[j][r] = g[j][r];
        }
    }
    int ans = c ? 0 : mod - 1;
    for (int r = 0; r < 3; ++r)
        ans = (ans + f[c][r]) % mod;
    cout << ans;
}
