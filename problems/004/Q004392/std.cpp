#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[2][505][3][3][4], ok[4][8];
char a[505];
int main()
{
    int n, m, k, u = 0;
    cin >> n >> m >> k >> a;
    while (m--)
    {
        string s;
        cin >> s;
        int x = 0;
        for (char c : s)
            x = x * 2 + c - 'A';
        ok[s.size()][x] = 1;
    }
    f[0][0][1][1][0] = 1;
    for (int i = 0; i < n; ++i)
    {
        memset(f[u ^ 1], 0, sizeof f[u ^ 1]);
        for (int j = 0; j <= i; ++j)
        {
            for (int x = 0; x < 3; ++x)
            {
                for (int y = 0; y < 3; ++y)
                {
                    for (int s = 0; s < 4; ++s)
                    {
                        int v = f[u][j][x][y][s];
                        if (!v)
                            continue;
                        for (int c = 0; c < 2; ++c)
                        {
                            if (a[i] != '?' && a[i] != 'A' + c)
                                continue;
                            int t = s * 2 + c, b = j + 1;
                            if (i >= 1 && ok[2][t & 3])
                                b = min(b, j - x + 2);
                            if (i >= 2 && ok[3][t])
                                b = min(b, j - x - y + 3);
                            int &z = f[u ^ 1][b][b - j + 1][x][t & 3];
                            z = (z + v) % mod;
                        }
                    }
                }
            }
        }
        u ^= 1;
    }
    int ans = 0;
    for (int x = 0; x < 3; ++x)
    {
        for (int y = 0; y < 3; ++y)
        {
            for (int s = 0; s < 4; ++s)
                ans = (ans + f[u][k][x][y][s]) % mod;
        }
    }
    cout << ans;
}
