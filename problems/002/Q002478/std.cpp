#include <bits/stdc++.h>
using namespace std;
const long long T = 1000000000000000000LL;
long long s[70], p[70];
int main()
{
    int n, q, m = 1;
    scanf("%d%d", &n, &q);
    s[1] = p[1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int b;
        scanf("%d", &b);
        if (i == m && i < n && s[i] <= (T - 1) / b)
        {
            s[i + 1] = s[i] * b + 1;
            p[i + 1] = p[i] * b;
            m++;
        }
    }
    while (q--)
    {
        long long k, t = 0;
        scanf("%lld", &k);
        for (int i = m; i >= 1; --i)
        {
            long long d = (k - 1) / s[i];
            k -= d * s[i];
            t += d * p[i];
            if (k == s[i])
            {
                printf("%lld %d\n", t + p[i], i);
                break;
            }
        }
    }
}
