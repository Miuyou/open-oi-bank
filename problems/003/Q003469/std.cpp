#include <bits/stdc++.h>
using namespace std;
double f[255][255];
int main()
{
    int n, h, l, r;
    cin >> n >> h >> l >> r;
    for (int i = 0; i < h; ++i)
        f[i][0] = 1;
    for (int i = 1; i < h; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            for (int k = 1; k <= j; ++k)
                f[i][j] += f[i - 1][k - 1] * f[i - 1][j - k];
            f[i][j] /= j;
        }
    }
    double ans = 0;
    for (int i = l; i <= r; ++i)
        ans += f[h - 1][i - 1] * f[h - 1][n - i];
    printf("%.12f\n", ans / n);
}
