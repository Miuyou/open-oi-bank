#include <bits/stdc++.h>
using namespace std;
double f[85][85][85][3];
int main()
{
    int a, b, c;
    cin >> a >> b >> c;
    for (int i = 0; i <= a; ++i)
    {
        for (int j = 0; j <= b; ++j)
        {
            for (int k = 0; k <= c; ++k)
            {
                double d = i * j + j * k + k * i;
                for (int x = 0; x < 3; ++x)
                {
                    double &v = f[i][j][k][x];
                    if (d == 0)
                    {
                        v = x == 0 ? i > 0 : (x == 1 ? j > 0 : k > 0);
                        continue;
                    }
                    if (i && j)
                        v += i * j * f[i][j - 1][k][x];
                    if (j && k)
                        v += j * k * f[i][j][k - 1][x];
                    if (k && i)
                        v += k * i * f[i - 1][j][k][x];
                    v /= d;
                }
            }
        }
    }
    printf("%.12f %.12f %.12f\n", f[a][b][c][0], f[a][b][c][1], f[a][b][c][2]);
}
