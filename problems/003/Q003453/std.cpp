#include <bits/stdc++.h>
using namespace std;
double f[2505][2], g[2505][2];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        cin >> x >> y;
        double a = x / 100.0, b = y / 100.0;
        for (int j = 0; j <= k; ++j)
        {
            g[j][0] = f[j][0] * (1 - a) + f[j][1] * (1 - b);
            g[j][1] = j ? f[j - 1][0] * a + f[j - 1][1] * b : 0;
        }
        for (int j = 0; j <= k; ++j)
        {
            f[j][0] = g[j][0];
            f[j][1] = g[j][1];
        }
    }
    printf("%.12f\n", f[k][0] + f[k][1]);
}
