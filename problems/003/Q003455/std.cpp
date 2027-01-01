#include <bits/stdc++.h>
using namespace std;
double f[3005];
int main()
{
    int n, m, r, b;
    cin >> n >> m >> r >> b;
    f[0] = 1;
    for (int i = 0; i < r; ++i)
    {
        for (int j = 0; j < b; ++j)
        {
            double p = f[j] / (n + m - i - j);
            if (j + 1 < b)
                f[j + 1] += p * (m - j);
            f[j] = p * (n - i);
        }
    }
    double ans = 0;
    for (int j = 0; j < b; ++j)
        ans += f[j];
    printf("%.12f\n", ans);
}
