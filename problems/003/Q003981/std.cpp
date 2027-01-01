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
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
point a[200005], p[200005], st[200005];
int top;
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        read(a[i]), p[i] = a[i];
    sort(p, p + n);
    for (int i = 0; i < n; ++i)
    {
        if (i + 1 < n && p[i].x == p[i + 1].x)
            continue;
        while (top >= 2 && cross(st[top - 1], st[top], p[i]) > 0)
            --top;
        st[++top] = p[i];
    }
    int k = 1;
    for (int i = 2; i <= top; ++i)
        if (st[i].y > st[k].y)
            k = i;
    set<point> s(st + k, st + top + 1);
    vector<int> ans;
    for (int i = 0; i < n; ++i)
        if (s.count(a[i]))
            ans.push_back(i + 1);
    printf("%d\n", (int)ans.size());
    for (int i = 0; i < (int)ans.size(); ++i)
        printf("%d%c", ans[i], i + 1 == (int)ans.size() ? '\n' : ' ');
}
