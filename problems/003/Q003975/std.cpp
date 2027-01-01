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
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
vector<point> boundary(vector<point> a)
{
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    if (a.size() <= 1)
        return a;
    vector<point> b;
    for (int k = 0; k < 2; ++k)
    {
        int s = b.size();
        for (point p : a)
        {
            int t = b.size();
            while (t >= s + 2 && cross(b[t - 2], b[t - 1], p) < 0)
            {
                b.pop_back();
                --t;
            }
            b.push_back(p);
        }
        b.pop_back();
        reverse(a.begin(), a.end());
    }
    return b;
}
int main()
{
    int n;
    cin >> n;
    vector<point> a(n);
    for (point &p : a)
        read(p);
    vector<point> b = a;
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    map<point, int> ans;
    for (int k = 1; !b.empty(); ++k)
    {
        for (point p : boundary(b))
            ans[p] = k;
        vector<point> c;
        for (point p : b)
            if (!ans.count(p))
                c.push_back(p);
        b.swap(c);
    }
    for (int i = 0; i < n; ++i)
        printf("%d%c", ans[a[i]], i + 1 == n ? '\n' : ' ');
}
