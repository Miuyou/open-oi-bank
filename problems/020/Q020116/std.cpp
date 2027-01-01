#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
struct Func
{
    long long s, a, b;
    long long get(long long x) const
    {
        return clamp(x + s, a, b);
    }
} pre[N], suf[N];
long long c, d[N], l[N], r[N];
int first(int i, long long target)
{
    int left = 0, right = c + 1;
    while (left < right)
    {
        int mid = (left + right) / 2;
        long long z = pre[i - 1].get(mid) + d[i];
        if (suf[i + 1].get(z) >= target)
            right = mid;
        else
            left = mid + 1;
    }
    return left;
}
int main()
{
    int n;
    cin >> n >> c;
    pre[0] = {0, 0, c};
    for (int i = 1; i <= n; ++i)
    {
        cin >> d[i] >> l[i] >> r[i];
        Func g = pre[i - 1];
        pre[i] = {g.s + d[i], clamp(g.a + d[i], l[i], r[i]), clamp(g.b + d[i], l[i], r[i])};
    }
    suf[n + 1] = {0, -2000000000, 2000000000};
    for (int i = n; i >= 1; --i)
    {
        Func g = suf[i + 1];
        suf[i] = {g.s + d[i], g.get(l[i]), g.get(r[i])};
    }
    for (int i = 1; i <= n; ++i)
    {
        int u = first(i, suf[i + 1].get(l[i]));
        int v = first(i, suf[i + 1].get(r[i]) + 1);
        cout << u + c + 1 - v << " ";
        if (u)
            cout << 0;
        else if (v <= c)
            cout << v;
        else
            cout << -1;
        cout << "\n";
    }
}
