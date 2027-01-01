#include <bits/stdc++.h>
using namespace std;
int a[200005];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 0; i < n; ++i)
        scanf("%d", &a[i]);
    long double p = 2 * acosl(-1) / n;
    while (q--)
    {
        long long k;
        cin >> k;
        k = (k % n + n) % n;
        long double x = 0, y = 0;
        for (int i = 0; i < n; ++i)
        {
            long double t = p * (i * k % n);
            x += a[i] * cosl(t);
            y -= a[i] * sinl(t);
        }
        printf("%.12Lf %.12Lf\n", x, y);
    }
}
