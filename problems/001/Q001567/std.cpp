#include <bits/stdc++.h>
using namespace std;
const int N = 10000 + 10;
int n, b[N], h[N], a[N];
long long v;
bool check(long double x)
{
    long double sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (x <= b[i])
            continue;
        if (x >= b[i] + h[i])
            sum += h[i] * a[i];
        else
            sum += (x - b[i]) * a[i];
    }
    return sum >= v;
}
int main()
{
    cin >> n >> v;
    long long cap = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> b[i] >> h[i] >> a[i];
        cap += 1LL * h[i] * a[i];
    }
    if (cap < v)
    {
        cout << -1;
        return 0;
    }
    long double l = 0, r = 20000;
    for (int i = 1; i <= 80; ++i)
    {
        long double mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid;
    }
    printf("%.10Lf", r);
}
