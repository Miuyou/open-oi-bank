#include <bits/stdc++.h>
using namespace std;
int a[200005];
int main()
{
    int n, k;
    cin >> n >> k;
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        s += a[i];
    }
    long double v = 0;
    for (int i = 1; i <= n; ++i)
    {
        long double p = a[i] / 100.0L;
        long double d = (1LL * a[i] * n - s) / (100.0L * n) * k;
        v += k * p * (1 - p) + d * d;
    }
    long double q = s / (100.0L * n);
    printf("%.15Lf %.15Lf\n", v / n, k * q * (1 - q));
}
