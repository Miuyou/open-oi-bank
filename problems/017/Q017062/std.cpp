#include <bits/stdc++.h>
using namespace std;
const int inf = 2100000000;
int f[2][2010][3];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int j = 1; j <= k; ++j)
        fill(f[1][j], f[1][j] + 3, inf);
    for (int x = 0; x < 3; ++x)
        cin >> f[1][0][x];
    for (int i = 2; i <= n; ++i)
    {
        int t = i % 2, c[3];
        cin >> c[0] >> c[1] >> c[2];
        for (int j = 0; j <= k; ++j)
            fill(f[t][j], f[t][j] + 3, inf);
        for (int j = 0; j <= k; ++j)
            for (int x = 0; x < 3; ++x)
            {
                if (f[1 - t][j][x] == inf)
                    continue;
                for (int y = 0; y < 3; ++y)
                {
                    int u = j + (x == y);
                    if (u <= k)
                        f[t][u][y] = min(f[t][u][y], f[1 - t][j][x] + c[y]);
                }
            }
    }
    cout << *min_element(f[n % 2][k], f[n % 2][k] + 3);
}
