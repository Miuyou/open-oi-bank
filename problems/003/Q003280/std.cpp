#include <bits/stdc++.h>
using namespace std;
const int N = 205;
const int mod = 1000000007;
int f[N][N][105][2];
char a[N], b[N], c[N * 2];
void add(int &x, int y)
{
    x = (x + y) % mod;
}
int main()
{
    int lim;
    cin >> lim >> (a + 1) >> (b + 1) >> (c + 1);
    int n = strlen(a + 1), m = strlen(b + 1);
    f[1][0][0][0] = (a[1] == c[1]);
    f[0][1][0][1] = (b[1] == c[1]);
    for (int i = 0; i <= n; ++i)
    {
        for (int j = 0; j <= m; ++j)
        {
            for (int k = 0; k <= lim; ++k)
            {
                for (int t = 0; t < 2; ++t)
                {
                    int x = f[i][j][k][t];
                    if (!x)
                        continue;
                    if (i < n && a[i + 1] == c[i + j + 1] && k + t <= lim)
                        add(f[i + 1][j][k + t][0], x);
                    if (j < m && b[j + 1] == c[i + j + 1] && k + 1 - t <= lim)
                        add(f[i][j + 1][k + 1 - t][1], x);
                }
            }
        }
    }
    cout << (f[n][m][lim][0] + f[n][m][lim][1]) % mod;
}
