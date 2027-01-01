#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
double a[N];
bool take(double d, int t, double u)
{
    if (d <= 0 || u == 0)
        return true;
    if (d > 5 * t)
        return false;
    return u < exp(-d / t);
}
int main()
{
    int n, q, x;
    cin >> n >> q >> x;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int best = x;
    while (q--)
    {
        int y, t;
        double u;
        cin >> y >> t >> u;
        if (take(a[y] - a[x], t, u))
            x = y;
        if (a[x] < a[best])
            best = x;
        cout << x << " " << best << "\n";
    }
}
