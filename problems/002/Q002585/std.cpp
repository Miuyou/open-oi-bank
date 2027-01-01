#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n;
long long a[N], b[N];
void add(int x, long long v)
{
    for (int i = x; i <= n; i += i & -i)
    {
        a[i] += v;
        b[i] += v * x;
    }
}
long long sum(int x)
{
    long long s = 0, t = 0;
    for (int i = x; i; i -= i & -i)
    {
        s += a[i];
        t += b[i];
    }
    return (x + 1) * s - t;
}
int main()
{
    int q;
    cin >> n >> q;
    while (q--)
    {
        int op, l, r, v;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 1)
        {
            scanf("%d", &v);
            add(l, v);
            add(r + 1, -v);
        }
        else
            printf("%lld\n", sum(r) - sum(l - 1));
    }
}
