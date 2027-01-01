#include <bits/stdc++.h>
using namespace std;
int a[20], p[20][20];
double f[1 << 15];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
            cin >> p[i][j];
    }
    for (int i = 0; i < n; ++i)
        f[1 << i] = a[i];
    for (int s = 1; s < (1 << n); ++s)
    {
        int k = __builtin_popcount(s);
        if (k == 1)
            continue;
        double sum = 0;
        for (int i = 0; i < n; ++i)
        {
            if (!(s >> i & 1))
                continue;
            for (int j = i + 1; j < n; ++j)
            {
                if (!(s >> j & 1))
                    continue;
                sum += p[i][j] * f[s ^ (1 << j)] + p[j][i] * f[s ^ (1 << i)];
            }
        }
        f[s] = sum / (50 * k * (k - 1));
    }
    printf("%.12f\n", f[(1 << n) - 1]);
}
