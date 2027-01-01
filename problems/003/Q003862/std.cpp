#include <bits/stdc++.h>
using namespace std;
long double v[200005];
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    long double hi = -INFINITY;
    for (int i = 1; i <= n; ++i)
    {
        int w, p;
        scanf("%d%d", &w, &p);
        if ((a && p == 0) || (b && p == 100))
        {
            v[i] = -INFINITY;
            continue;
        }
        v[i] = logl(w);
        if (a)
            v[i] += a * logl(p / 100.0L);
        if (b)
            v[i] += b * logl((100 - p) / 100.0L);
        hi = max(hi, v[i]);
    }
    if (!isfinite(hi))
    {
        puts("NA");
        return 0;
    }
    long double s = 0;
    for (int i = 1; i <= n; ++i)
        s += expl(v[i] - hi);
    printf("%.15Lf\n", expl(v[1] - hi) / s);
}
