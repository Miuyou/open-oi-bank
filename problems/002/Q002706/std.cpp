#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, a[N];
long long c[N], d[N];
void change(int x, int v)
{
    for (int i = x; i <= n; i += i & -i)
    {
        c[i] += v - a[x];
        d[i] += v * v - a[x] * a[x];
    }
    a[x] = v;
}
long long sum(long long b[], int x)
{
    long long s = 0;
    for (; x; x -= x & -x)
        s += b[x];
    return s;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        change(i, x);
    }
    long long z = 0;
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        int l = (x + z) % n + 1;
        if (op == 1)
            change(l, y);
        else
        {
            int r = (y + z) % n + 1;
            if (l > r)
                swap(l, r);
            long long s = sum(c, r) - sum(c, l - 1);
            long long t = sum(d, r) - sum(d, l - 1);
            z = t * (r - l + 1) - s * s;
            printf("%lld\n", z);
        }
    }
}
