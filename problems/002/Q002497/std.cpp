#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long a[N], s[N];
int main()
{
    int n, q, m = 0;
    scanf("%d%d", &n, &q);
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long t, d, c, b;
        scanf("%lld%lld%lld%lld", &t, &d, &c, &b);
        sum += t * d;
        if (t * (d - c) > b)
            a[++m] = t * (d - c) - b;
    }
    sort(a + 1, a + m + 1, greater<long long>());
    for (int i = 1; i <= m; ++i)
        s[i] = s[i - 1] + a[i];
    while (q--)
    {
        int k;
        scanf("%d", &k);
        k = min(k, m);
        printf("%lld %d\n", sum - s[k], k);
    }
}
