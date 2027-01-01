#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    long long c, l, r;
    bool operator<(const node &v) const
    {
        return c == v.c ? l < v.l : c < v.c;
    }
} a[N];
int main()
{
    long long n, x, d;
    cin >> n >> x >> d;
    if (!d)
    {
        cout << (x ? n + 1 : 1);
        return 0;
    }
    if (d < 0)
    {
        x = -x;
        d = -d;
    }
    for (long long i = 0; i <= n; ++i)
    {
        long long l = i * x + i * (i - 1) / 2 * d, c = (l % d + d) % d;
        l = (l - c) / d;
        a[i] = {c, l, l + i * (n - i)};
    }
    sort(a, a + n + 1);
    long long ans = 0, r = 0;
    for (int i = 0; i <= n; ++i)
    {
        if (!i || a[i].c != a[i - 1].c)
            r = a[i].l - 1;
        ans += max(0LL, a[i].r - max(a[i].l - 1, r));
        r = max(r, a[i].r);
    }
    cout << ans;
}
