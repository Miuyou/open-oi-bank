#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n;
long long a[N], c[N], d[N], z;
int pos(int x)
{
    return (x + z) % n + 1;
}
void add(int p, long long v)
{
    a[p] += v;
    for (int i = p; i <= n; i += i & -i)
    {
        c[i] += v;
        d[i] += v * p;
    }
}
long long sum(int x, int p)
{
    long long res = 0;
    for (; x; x -= x & -x)
        res += c[x] * p - d[x];
    return res;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        scanf("%d", &w);
        add(i, w);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        int l = pos(x), r = pos(y);
        if (op == 1)
        {
            long long v = a[l];
            add(l, -v);
            add(r, v);
        }
        else
        {
            int t;
            scanf("%d", &t);
            int p = pos(t);
            if (l > r)
                swap(l, r);
            z = 0;
            if (l <= p)
                z += sum(min(p, r), p) - sum(l - 1, p);
            if (p < r)
                z += sum(max(p, l - 1), p) - sum(r, p);
            printf("%lld\n", z);
        }
    }
}
