#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q;
long long s[N], d[N], t[N];
long long sum(long long x)
{
    if (!x)
        return 0;
    int i = lower_bound(d + 1, d + n + 1, x) - d;
    long long y = x - d[i - 1];
    return t[i - 1] + y / i * s[i] + s[y % i];
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
    }
    for (int i = 1; i <= n; ++i)
    {
        long long b;
        cin >> b;
        d[i] = d[i - 1] + i * b;
        t[i] = t[i - 1] + b * s[i];
    }
    while (q--)
    {
        long long l, r;
        cin >> l >> r;
        cout << sum(r) - sum(l - 1) << "\n";
    }
}
