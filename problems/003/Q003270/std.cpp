#include <bits/stdc++.h>
using namespace std;
const int N = 155;
int f[N][N][N];
char a[N], b[N], c[N];
int main()
{
    cin >> (a + 1) >> (b + 1) >> (c + 1);
    int n = strlen(a + 1), m = strlen(b + 1), p = strlen(c + 1);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            for (int k = 1; k <= p; ++k)
            {
                int &x = f[i][j][k];
                x = max({f[i - 1][j][k], f[i][j - 1][k], f[i][j][k - 1]});
                if (a[i] == b[j] && a[i] == c[k])
                    x = max(x, f[i - 1][j - 1][k - 1] + 1);
            }
        }
    }
    cout << f[n][m][p];
}
