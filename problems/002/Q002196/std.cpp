#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int main()
{
    int n;
    string a, b, c;
    cin >> n >> a >> b >> c;
    int f[2] = {1, 0};
    for (int i = n - 1; i >= 0; --i)
    {
        int g[2] = {};
        for (int x = 0; x <= 9; ++x)
        {
            if (a[i] != '?' && a[i] != '0' + x)
                continue;
            for (int y = 0; y <= 9; ++y)
            {
                if (b[i] != '?' && b[i] != '0' + y)
                    continue;
                for (int t = 0; t < 2; ++t)
                {
                    int z = x + y + t;
                    if (c[i + 1] != '?' && c[i + 1] != '0' + z % 10)
                        continue;
                    int &v = g[z / 10];
                    v = (v + f[t]) % mod;
                }
            }
        }
        f[0] = g[0];
        f[1] = g[1];
    }
    int ans = 0;
    for (int t = 0; t < 2; ++t)
        if (c[0] == '?' || c[0] == '0' + t)
            ans = (ans + f[t]) % mod;
    cout << ans;
}
