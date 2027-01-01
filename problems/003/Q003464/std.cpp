#include <bits/stdc++.h>
using namespace std;
long double f[1000005];
int main()
{
    int t, w, l, r;
    cin >> t >> w >> l >> r;
    f[0] = 1;
    long double sum = 0, ans = 0;
    for (int i = 1; i <= t + w - 1; ++i)
    {
        if (i - 1 < t)
            sum += f[i - 1];
        if (i - w - 1 >= 0 && i - w - 1 < t)
            sum -= f[i - w - 1];
        f[i] = sum / w;
        if (l <= i && i <= r)
            ans += f[i];
    }
    printf("%.15Lf\n", ans);
}
