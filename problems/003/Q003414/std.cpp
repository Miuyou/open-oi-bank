#include <bits/stdc++.h>
using namespace std;
long long f[10][2][2][2], g[10][2][2][2];
int main()
{
    int a, b, t;
    cin >> a >> b >> t;
    f[0][0][0][0] = 1;
    do
    {
        memset(g, 0, sizeof g);
        for (int k = 0; k <= t; ++k)
        {
            for (int c = 0; c <= 1; ++c)
            {
                for (int p = 0; p <= 1; ++p)
                {
                    for (int q = 0; q <= 1; ++q)
                    {
                        long long num = f[k][c][p][q];
                        if (!num)
                            continue;
                        for (int x = 0; x <= 9; ++x)
                        {
                            for (int y = 0; y <= 9; ++y)
                            {
                                int u = (x + y + c >= 10);
                                int r = x == a % 10 ? p : x > a % 10;
                                int s = y == b % 10 ? q : y > b % 10;
                                if (k + u <= t)
                                    g[k + u][u][r][s] += num;
                            }
                        }
                    }
                }
            }
        }
        memcpy(f, g, sizeof f);
        a /= 10;
        b /= 10;
    } while (a || b);
    cout << f[t][0][0][0] + f[t][1][0][0];
}
