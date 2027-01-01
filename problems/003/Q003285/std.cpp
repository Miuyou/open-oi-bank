#include <bits/stdc++.h>
using namespace std;
const int N = 46;
const int mod = 1000000007;
int f[N][N][N][N];
void add(int &x, int y)
{
    x = (x + y) % mod;
}
int main()
{
    string a, b, t;
    cin >> a >> b >> t;
    int n = a.size(), m = b.size(), ans = 0;
    f[0][0][0][0] = 1;
    for (int i = 0; i <= n; ++i)
    {
        for (int j = 0; i + j <= n; ++j)
        {
            for (int p = 0; p <= m; ++p)
            {
                for (int q = 0; p + q <= m; ++q)
                {
                    int x = f[i][j][p][q];
                    if (!x)
                        continue;
                    if (i + j == n && p + q == m)
                    {
                        add(ans, x);
                        continue;
                    }
                    char c = t[i + j + p + q];
                    if (i + j < n && a[i] == c)
                        add(f[i + 1][j][p][q], x);
                    if (i + j + 1 < n && a[n - 1 - j] == c)
                        add(f[i][j + 1][p][q], x);
                    if (p + q < m && b[p] == c)
                        add(f[i][j][p + 1][q], x);
                    if (p + q + 1 < m && b[m - 1 - q] == c)
                        add(f[i][j][p][q + 1], x);
                }
            }
        }
    }
    cout << ans;
}
