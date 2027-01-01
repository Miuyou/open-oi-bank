#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, a[N], c[N];
long long s[N], w[N];
void add(int x, int d)
{
    for (int i = x; i <= n; i += i & -i)
    {
        c[i] += d;
        s[i] += d * x;
        w[i] += 1LL * d * x * x;
    }
}
long long get(int x, long long y)
{
    long long z = 0;
    for (; x; x -= x & -x)
        z += w[x] - 2 * y * s[x] + y * y * c[x];
    return z;
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        add(a[i], 1);
    }
    while (q--)
    {
        int t, x, y;
        cin >> t >> x >> y;
        if (t == 1)
        {
            add(a[x], -1);
            a[x] = y;
            add(a[x], 1);
        }
        else
            cout << get(x - 1, x) + get(n, y) - get(y, y) << '\n';
    }
}
