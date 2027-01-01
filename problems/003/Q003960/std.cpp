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
long long cross(point a, point b)
{
    return a.x * b.y - a.y * b.x;
}
struct seg
{
    int l, r;
};
bool cmp(seg x, seg y)
{
    if (x.l != y.l)
        return x.l < y.l;
    return x.r > y.r;
}
point p[30005];
seg a[30005];
int st[30005], top;
long long ans[30005];
__int128 s[30005];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        read(p[i]);
        if (i > 1)
            s[i] = s[i - 1] + cross(p[i - 1], p[i]);
    }
    a[0] = {1, n};
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        a[i] = {min(x, y), max(x, y)};
    }
    sort(a, a + m + 1, cmp);
    for (int i = 0; i <= m; ++i)
    {
        int l = a[i].l, r = a[i].r;
        ans[i] = abs((long long)(s[r] - s[l] + cross(p[r], p[l])));
        while (top && a[st[top]].r < r)
            --top;
        if (top)
            ans[st[top]] -= ans[i];
        st[++top] = i;
    }
    sort(ans, ans + m + 1);
    for (int i = 0; i <= m; ++i)
        printf("%lld%c", ans[i], i < m ? ' ' : '\n');
}
