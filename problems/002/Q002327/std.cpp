#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
const int mod = 1000000007;
char a[N][N];
int f[N][N];
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    for (int i = 0; i < n; ++i)
        cin >> (a[i] + 1);
    f[s - 1][1] = 1;
    for (int j = 2; j <= m; ++j)
    {
        for (int i = 0; i < n; ++i)
        {
            if (a[i][j] == '#')
                continue;
            for (int k = 1; k <= 2 && k < j; ++k)
            {
                int d = 3 - k;
                int x = (i + d) % n, y = (i - d + 2 * n) % n;
                f[i][j] = (f[i][j] + f[x][j - k]) % mod;
                if (x != y)
                    f[i][j] = (f[i][j] + f[y][j - k]) % mod;
            }
        }
    }
    cout << f[t - 1][m];
}
