#include <bits/stdc++.h>
using namespace std;
int a[1005], b[1005], p[1005];
long double f[1005];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i] >> p[i];
    for (int i = n; i; --i)
    {
        int r = n - i + 1;
        for (int j = min(k, r); j; --j)
        {
            long double x = a[i] + f[j - 1], y = b[i] + f[j - 1];
            if (j < r)
            {
                x = max(x, f[j]);
                y = max(y, f[j]);
            }
            f[j] = (x * p[i] + y * (100 - p[i])) / 100;
        }
    }
    printf("%.12Lf\n", f[k]);
}
