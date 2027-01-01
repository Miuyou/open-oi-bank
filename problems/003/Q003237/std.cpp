#include <bits/stdc++.h>
using namespace std;
int w[200005];
int main()
{
    int n, k;
    long long s = 0;
    cin >> n >> k;
    for (int i = 0; i <= n; ++i)
    {
        scanf("%d", &w[i]);
        s += w[i];
    }
    long long t = s;
    long double ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        t -= w[i - 1];
        if (t == s)
            ans += 1;
        else if (t)
            ans -= expm1l(k * log1pl(-(long double)t / s));
    }
    printf("%.12Lf\n", ans);
}
