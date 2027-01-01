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
long long dot(point a, point b, point c)
{
    return (b.x - a.x) * (c.x - a.x) + (b.y - a.y) * (c.y - a.y);
}
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
point p[200005];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        read(p[i]);
    int s = min_element(p, p + n) - p, i = s;
    vector<int> ans;
    do
    {
        int j = (i + 1) % n;
        for (int k = 0; k < n; ++k)
        {
            long long d = cross(p[i], p[j], p[k]);
            if (d < 0 || (!d && dis(p[i], p[k]) > dis(p[i], p[j])))
                j = k;
        }
        int cnt = 0;
        for (int k = 0; k < n; ++k)
            if (!cross(p[i], p[j], p[k]) && dot(p[k], p[i], p[j]) < 0)
                ++cnt;
        ans.push_back(cnt);
        i = j;
    } while (i != s);
    printf("%d\n", (int)ans.size());
    for (int j = 0; j < (int)ans.size(); ++j)
        printf("%d%c", ans[j], j + 1 == (int)ans.size() ? '\n' : ' ');
}
