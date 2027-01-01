#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, k;
    cin >> a >> b >> k;
    if (!a)
    {
        puts("NA");
        return 0;
    }
    long long n = a + b;
    long double hit = 1;
    if (k <= b)
    {
        long double l = 0;
        for (int i = 0; i < k; ++i)
            l += log1pl(-(long double)a / (n - i));
        hit = -expm1l(l);
    }
    long double u = (long double)k * a / n / hit, v = 1;
    if (k > 1)
        v += (long double)(k - 1) * (a - 1) / (n - 1);
    printf("%.15Lf %.15Lf\n", u, v);
}
