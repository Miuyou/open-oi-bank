#include <bits/stdc++.h>
using namespace std;
const int N = 125;
const int mod = 1000000007;
int f[2][N][N];
char a[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> (a + 1);
        int p = i & 1, q = p ^ 1, s = count(a + 1, a + m + 1, '*');
        for (int x = 1; x <= m; ++x)
        {
            for (int y = x + 1; y <= m; ++y)
            {
                int &v = f[p][x][y];
                v = 0;
                if (a[x] == '#' || a[y] == '#')
                    continue;
                if ((a[x] == '*') + (a[y] == '*') != s)
                    continue;
                if (i == 1)
                {
                    v = (x == 1 && y == m);
                    continue;
                }
                for (int j = x - 1; j <= x + 1; ++j)
                    for (int k = y - 1; k <= y + 1; ++k)
                        v = (v + f[q][j][k]) % mod;
            }
        }
    }
    int ans = 0;
    for (int x = 1; x <= m; ++x)
        for (int y = x + 1; y <= m; ++y)
            ans = (ans + f[n & 1][x][y]) % mod;
    cout << ans;
}
