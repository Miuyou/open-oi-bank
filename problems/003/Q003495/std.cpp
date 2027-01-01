#include <bits/stdc++.h>
using namespace std;
double f[1005][1005];
int main()
{
    int n, m, r, c;
    cin >> n >> m >> r >> c;
    for (int i = n; i >= r; --i)
    {
        for (int j = m; j >= c; --j)
        {
            if (i == n && j == m)
                continue;
            double x = n * m;
            x += (n - i) * j * f[i + 1][j];
            x += i * (m - j) * f[i][j + 1];
            x += (n - i) * (m - j) * f[i + 1][j + 1];
            f[i][j] = x / (n * m - i * j);
        }
    }
    printf("%.12f\n", f[r][c]);
}
