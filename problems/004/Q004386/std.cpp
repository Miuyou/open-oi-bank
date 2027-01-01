#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int c[2][61], s[2][61];
int main()
{
    int n, u = 0;
    cin >> n;
    c[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a[2];
        cin >> a[0] >> a[1];
        memset(c[u ^ 1], 0, sizeof c[u ^ 1]);
        memset(s[u ^ 1], 0, sizeof s[u ^ 1]);
        for (int x = 0; x <= 60; ++x)
        {
            for (int w : a)
            {
                int y = max(0, w - x);
                c[u ^ 1][y] = (c[u ^ 1][y] + c[u][x]) % mod;
                s[u ^ 1][y] = (s[u ^ 1][y] + s[u][x] + 1LL * c[u][x] * y) % mod;
            }
        }
        u ^= 1;
    }
    int ans = 0;
    for (int x = 0; x <= 60; ++x)
        ans = (ans + s[u][x]) % mod;
    cout << ans;
}
