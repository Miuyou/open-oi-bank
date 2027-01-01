#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int n, a[N];
long long c[N];
void add(int x, int v)
{
    if (x % 2 == 0)
        v = -v;
    for (int i = x; i <= n; i += i & -i)
        c[i] += v;
}
long long sum(int x)
{
    long long s = 0;
    for (int i = x; i; i -= i & -i)
        s += c[i];
    return s;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        add(i, a[i]);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            add(x, y - a[x]);
            a[x] = y;
        }
        else
        {
            long long ans = sum(max(x, y)) - sum(min(x, y) - 1);
            printf("%lld\n", x % 2 ? ans : -ans);
        }
    }
}
