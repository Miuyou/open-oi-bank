#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 1000000007;
int f[2][N][2];
int main()
{
    int n, m, k = 0, ans = 0;
    string s;
    cin >> n >> m >> s;
    while (k * k < m)
        ++k;
    if (k * k != m || 2 * k > n)
    {
        cout << 0;
        return 0;
    }
    for (int b = 0; b <= 1; ++b)
    {
        if (s[0] != '?' && s[0] - '0' != b)
            continue;
        for (int j = 0; j <= k; ++j)
            f[0][j][0] = f[0][j][1] = 0;
        f[0][0][b] = 1;
        for (int i = 1; i < n; ++i)
        {
            int t = i % 2;
            for (int j = 0; j <= k; ++j)
                f[t][j][0] = f[t][j][1] = 0;
            for (int j = 0; j <= k; ++j)
                for (int x = 0; x <= 1; ++x)
                    for (int y = 0; y <= 1; ++y)
                    {
                        if (s[i] != '?' && s[i] - '0' != y)
                            continue;
                        int r = j + (x == 0 && y == 1);
                        if (r <= k)
                            f[t][r][y] = (f[t][r][y] + f[1 - t][j][x]) % mod;
                    }
        }
        for (int x = 0; x <= 1; ++x)
        {
            int j = k - (x == 0 && b == 1);
            if (j >= 0)
                ans = (ans + f[(n - 1) % 2][j][x]) % mod;
        }
    }
    cout << ans;
}
