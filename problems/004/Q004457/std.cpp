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
bool operator==(point a, point b)
{
    return a.x == b.x && a.y == b.y;
}
bool cmpy(point a, point b)
{
    return a.y < b.y;
}
long long sq(long long x)
{
    return x * x;
}
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
point a[200005], b[200005], c[200005];
long long low = LLONG_MAX, secondbest = LLONG_MAX;
void solve(int l, int r)
{
    if (l == r)
        return;
    int m = (l + r) / 2;
    long long x = a[m].x;
    solve(l, m);
    solve(m + 1, r);
    merge(a + l, a + m + 1, a + m + 1, a + r + 1, b + l, cmpy);
    copy(b + l, b + r + 1, a + l);
    int k = 0;
    for (int i = l; i <= r; ++i)
        if (sq(a[i].x - x) < secondbest)
            c[++k] = a[i];
    for (int i = 1; i <= k; ++i)
        for (int j = i + 1; j <= k && sq(c[j].y - c[i].y) < secondbest; ++j)
        {
            long long d = dis(c[i], c[j]);
            if (d < low)
                secondbest = low, low = d;
            else if (d > low)
                secondbest = min(secondbest, d);
        }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        read(a[i]);
    sort(a + 1, a + n + 1);
    n = unique(a + 1, a + n + 1) - a - 1;
    solve(1, n);
    cout << (secondbest == LLONG_MAX ? -1LL : secondbest) << '\n';
}
