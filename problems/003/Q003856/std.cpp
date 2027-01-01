#include <bits/stdc++.h>
using namespace std;
long double p[300005];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        p[i] = x / 100.0L;
    }
    long double ans = 0;
    for (int i = 1; i < n; ++i)
    {
        long double q = p[i] * p[i + 1];
        ans += q * (1 - q);
        if (i > 1)
            ans += 2 * p[i - 1] * q * (1 - p[i]);
    }
    printf("%.12Lf\n", ans);
}
