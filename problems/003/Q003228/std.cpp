#include <bits/stdc++.h>
using namespace std;
long double both(long long a, long long s)
{
    return (long double)a / s * (a - 1) / (s - 1);
}
int main()
{
    int n;
    cin >> n;
    long long red = 0, tot = 0;
    long double ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long a, b;
        scanf("%lld%lld", &a, &b);
        ans += both(a, a + b);
        red += a;
        tot += a + b;
    }
    printf("%.15Lf %.15Lf\n", ans / n, both(red, tot));
}
