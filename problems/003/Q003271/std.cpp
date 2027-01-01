#include <bits/stdc++.h>
using namespace std;
int f[2][810][35];
char a[810], b[810];
int main()
{
    int n, m, t;
    cin >> n >> m >> t >> (a + 1) >> (b + 1);
    for (int i = 1; i <= n; ++i)
    {
        int p = i & 1, q = p ^ 1;
        for (int j = 1; j <= m; ++j)
        {
            int d = (a[i] != b[j]);
            for (int k = 0; k <= t; ++k)
            {
                int &x = f[p][j][k];
                x = max(f[q][j][k], f[p][j - 1][k]);
                if (k >= d)
                    x = max(x, f[q][j - 1][k - d] + 1);
            }
        }
    }
    cout << f[n & 1][m][t];
}
