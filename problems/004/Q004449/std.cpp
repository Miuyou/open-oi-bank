#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
    int id;
};
bool operator<(point a, point b)
{
    return tie(a.x, a.y, a.id) < tie(b.x, b.y, b.id);
}
bool same(point a, point b)
{
    return a.x == b.x && a.y == b.y;
}
int n, cnt[200005];
long long ans[200005];
point a[200005];
void update(int i, long long d, int k)
{
    if (d < ans[i])
        ans[i] = d, cnt[i] = k;
    else if (d == ans[i])
        cnt[i] += k;
}
void scan()
{
    sort(a + 1, a + n + 1);
    for (int l = 0, i = 1, j; i <= n; l = i, i = j)
    {
        j = i + 1;
        while (j <= n && same(a[i], a[j]))
            ++j;
        if (l && a[l].x == a[i].x)
        {
            long long d = a[i].y - a[l].y;
            for (int k = l; k < i; ++k)
                update(a[k].id, d, j - i);
            for (int k = i; k < j; ++k)
                update(a[k].id, d, i - l);
        }
    }
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld%lld", &a[i].x, &a[i].y);
        a[i].id = i;
    }
    fill(ans + 1, ans + n + 1, LLONG_MAX);
    scan();
    for (int i = 1; i <= n; ++i)
        swap(a[i].x, a[i].y);
    scan();
    for (int i = 1; i <= n; ++i)
        printf("%lld %d\n", cnt[i] ? ans[i] : -1LL, cnt[i]);
}
