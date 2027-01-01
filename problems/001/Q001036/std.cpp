#include <bits/stdc++.h>
using namespace std;
struct Seg
{
    long long l, r;
    bool operator<(const Seg &b) const
    {
        return l < b.l;
    }
} a[200005];
int main()
{
    int n;
    long long b, c;
    cin >> b >> n >> c;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].l >> a[i].r;
    sort(a + 1, a + n + 1);
    a[n + 1] = {b, b};
    long long p = 0, ans = 0;
    for (int i = 1; i <= n + 1; ++i)
    {
        if (a[i].l > p)
        {
            long long k = (a[i].l - p + c - 1) / c;
            ans += k;
            p += k * c;
        }
        p = max(p, a[i].r);
    }
    cout << ans;
}
