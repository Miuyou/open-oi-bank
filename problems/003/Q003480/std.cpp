#include <bits/stdc++.h>
using namespace std;
double f[3005];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0] = 1;
    double ans = 0;
    for (int i = 0; i < n; ++i)
    {
        int p;
        cin >> p;
        double q = p / 100.0;
        for (int j = max(0, k - n + i); j < k; ++j)
            ans += f[j];
        for (int j = k - 1; j >= 1; --j)
            f[j] = f[j] * (1 - q) + f[j - 1] * q;
        f[0] *= 1 - q;
    }
    printf("%.12f\n", ans);
}
