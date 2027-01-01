#include <bits/stdc++.h>
using namespace std;
long long w[200005];
int main()
{
    int n;
    long long k, s = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &w[i]);
        s += w[i];
    }
    long double ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (!k)
            ans += 1;
        else if (w[i] != s)
            ans += expl(k * log1pl(-(long double)w[i] / s));
    }
    printf("%.15Lf\n", ans);
}
