#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], n;
long long c[N];
void add(int x, int v)
{
    for (; x <= n; x += x & -x)
        c[x] += v;
}
long long sum(int x)
{
    long long s = 0;
    for (; x; x -= x & -x)
        s += c[x];
    return s;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        add(i, a[i]);
    }
    long long z = 0;
    while (q--)
    {
        int op, x, y;
        cin >> op >> x >> y;
        x = (x + z) % n + 1;
        if (op == 1)
        {
            add(x, y - a[x]);
            a[x] = y;
        }
        else
        {
            y = (y + z) % n + 1;
            if (x > y)
                swap(x, y);
            z = sum(y) - sum(x - 1);
            printf("%lld\n", z);
        }
    }
}
