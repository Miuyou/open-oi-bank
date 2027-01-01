#include <bits/stdc++.h>
using namespace std;
long long f[32][2][2][2];
int main()
{
    int a, b, c;
    cin >> a >> b >> c;
    f[0][1][1][1] = 1;
    for (int i = 0; i < 30; ++i)
    {
        int k = 29 - i;
        int x = a >> k & 1, y = b >> k & 1, z = c >> k & 1;
        for (int p = 0; p < 2; ++p)
        {
            for (int q = 0; q < 2; ++q)
            {
                for (int r = 0; r < 2; ++r)
                {
                    for (int u = 0; u < 2; ++u)
                    {
                        if (p && u > x)
                            continue;
                        for (int v = 0; v < 2; ++v)
                        {
                            if (q && v > y)
                                continue;
                            int w = u ^ v;
                            if (r && w > z)
                                continue;
                            f[i + 1][p && u == x][q && v == y][r && w == z] += f[i][p][q][r];
                        }
                    }
                }
            }
        }
    }
    long long ans = 0;
    for (int p = 0; p < 2; ++p)
        for (int q = 0; q < 2; ++q)
            for (int r = 0; r < 2; ++r)
                ans += f[30][p][q][r];
    cout << ans;
}
