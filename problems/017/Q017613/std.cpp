#include <bits/stdc++.h>
using namespace std;
const int N = 260;
long long f[N][N][3];
int p[N];
int main()
{
    int n, b;
    cin >> n >> b;
    for (int i = 1; i <= n; ++i)
        for (int c = 0; c < 3; ++c)
            cin >> f[i][i][c];
    for (int i = 1; i < n; ++i)
        cin >> p[i];
    for (int d = 1; d < n; ++d)
        for (int l = 1, r = 1 + d; r <= n; ++l, ++r)
            for (int c = 0; c < 3; ++c)
            {
                int x = (c + 1) % 3, y = (c + 2) % 3;
                long long ans = -(1LL << 60);
                for (int k = l; k < r; ++k)
                {
                    ans = max(ans, f[l][k][x] + f[k + 1][r][y]);
                    ans = max(ans, f[l][k][y] + f[k + 1][r][x] - p[k]);
                }
                f[l][r][c] = ans;
            }
    cout << f[1][n][b];
}
