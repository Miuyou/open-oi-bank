#include <bits/stdc++.h>
using namespace std;
const int A = 100000, B = 316;
int a[A + 5], s[A + 5], cnt;
long long rem[B + 1], sum;
void add(int x, int v)
{
    if (!x)
        return;
    cnt += v;
    sum += x * v;
    for (int d = 1; d <= B; ++d)
        rem[d] += x % d * v;
    for (int i = x; i <= A; i += i & -i)
        s[i] += v;
}
int query(int x)
{
    int ans = 0;
    for (; x; x -= x & -x)
        ans += s[x];
    return ans;
}
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        add(a[i], 1);
    }
    while (q--)
    {
        int op, d, x;
        scanf("%d%d", &op, &d);
        if (op == 1)
        {
            scanf("%d", &x);
            add(a[d], -1);
            a[d] = x;
            add(a[d], 1);
        }
        else if (d <= B)
            printf("%lld\n", rem[d]);
        else
        {
            long long ans = sum;
            for (int j = d; j <= A; j += d)
                ans -= 1LL * d * (cnt - query(j - 1));
            printf("%lld\n", ans);
        }
    }
}
