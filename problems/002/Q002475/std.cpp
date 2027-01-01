#include <bits/stdc++.h>
using namespace std;
long long a[500010];
int n, id[500010];
long long near_sum(int i)
{
    long long s = 0;
    if (i > 1)
        s += abs(a[i] - a[i - 1]);
    if (i < n)
        s += abs(a[i] - a[i + 1]);
    return s;
}
int main()
{
    int q, t = 0, b = 0;
    long long ans = 0;
    scanf("%d%d", &n, &q);
    while (q--)
    {
        int op, x, i;
        scanf("%d", &op);
        if (op == 1)
        {
            scanf("%d%d", &i, &x);
            id[++t] = i;
            ans -= near_sum(i);
            a[i] = 1LL * x - b;
            ans += near_sum(i);
        }
        else
        {
            scanf("%d", &b);
            while (t)
                a[id[t--]] = 0;
            ans = 0;
        }
        printf("%lld\n", ans);
    }
}
