#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, t;
    cin >> n >> t;
    long double s = 0, f = 0;
    for (int i = 1; i <= n; ++i)
    {
        long double a;
        cin >> a;
        s += a;
        f += a * a;
    }
    while (t--)
        f += 2 * (s * s - f) / n / (n - 1);
    printf("%.12Lf\n", f);
}
