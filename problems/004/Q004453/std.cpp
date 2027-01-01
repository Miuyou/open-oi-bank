#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
};
void read(point &a)
{
    scanf("%lld%lld", &a.x, &a.y);
}
bool operator<(point a, point b)
{
    if (a.x != b.x)
        return a.x < b.x;
    return a.y < b.y;
}
const int N = 100005;
int n, m, idx[N], c[N];
point a[N];
long long y[N];
void add(int p, int d)
{
    for (; p <= m; p += p & -p)
        c[p] += d;
}
int sum(int p)
{
    int s = 0;
    for (; p; p -= p & -p)
        s += c[p];
    return s;
}
long long countpairs(long long t)
{
    fill(c + 1, c + m + 1, 0);
    int l = 1;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        while (a[i].x - a[l].x > 2 * t)
            add(idx[l++], -1);
        int u = lower_bound(y + 1, y + m + 1, a[i].y - 2 * t) - y - 1;
        int v = upper_bound(y + 1, y + m + 1, a[i].y + 2 * t) - y - 1;
        ans += sum(v) - sum(u);
        add(idx[i], 1);
    }
    return ans;
}
int main()
{
    long long k, l = 0, r = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        read(a[i]);
        y[i] = a[i].y;
        r = max({r, abs(y[i]), abs(a[i].x)});
    }
    sort(a + 1, a + n + 1);
    sort(y + 1, y + n + 1);
    m = unique(y + 1, y + n + 1) - y - 1;
    for (int i = 1; i <= n; ++i)
        idx[i] = lower_bound(y + 1, y + m + 1, a[i].y) - y;
    while (l < r)
    {
        long long mid = (l + r) / 2;
        if (countpairs(mid) >= k)
            r = mid;
        else
            l = mid + 1;
    }
    cout << l << ' ' << countpairs(l) << '\n';
}
