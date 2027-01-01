#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q;
long long h, a[N], d[N], c[N], s[N];
long long rounds(long long x)
{
    return x <= 0 ? 0 : (x + h - 1) / h;
}
void fix(int i)
{
    if (i < 1 || i >= n)
        return;
    long long v = rounds(a[i] + d[i] - a[i + 1]);
    for (int j = i; j < n; j += j & -j)
        s[j] += v - c[i];
    c[i] = v;
}
long long sum(int i)
{
    long long v = 0;
    for (; i; i -= i & -i)
        v += s[i];
    return v;
}
int main()
{
    cin >> n >> q >> h;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> d[i];
    for (int i = 1; i < n; ++i)
        fix(i);
    while (q--)
    {
        int op, i, x;
        cin >> op >> i >> x;
        if (op == 1)
        {
            a[i] = x;
            fix(i - 1);
            fix(i);
        }
        else
        {
            long long t;
            cin >> t;
            long long k = rounds(t - a[i]) + sum(x - 1) - sum(i - 1);
            cout << k * h + a[x] + d[x] << "\n";
        }
    }
}
