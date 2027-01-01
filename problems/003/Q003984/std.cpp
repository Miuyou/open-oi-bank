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
vector<point> hull(vector<point> a)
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
            while (t >= s + 2 && cross(b[t - 2], b[t - 1], p) <= 0)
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
long long cross(point a, point b)
{
    return a.x * b.y - a.y * b.x;
}
using item = array<long long, 3>;
vector<item> code(vector<point> a)
{
    int n = a.size();
    vector<point> b;
    vector<item> c;
    for (int i = 0; i < n; ++i)
    {
        point u = a[i], v = a[(i + 1) % n];
        b.push_back({v.x - u.x, v.y - u.y});
    }
    for (int i = 0; i < n; ++i)
    {
        point u = b[i], v = b[(i + 1) % n];
        c.push_back({u.x * u.x + u.y * u.y, u.x * v.x + u.y * v.y, cross(u, v)});
    }
    return c;
}
bool match(const vector<item> &a, const vector<item> &b)
{
    if (a.size() != b.size())
        return false;
    int n = a.size();
    vector<int> f(n);
    for (int i = 1, j = 0; i < n; ++i)
    {
        while (j && b[i] != b[j])
            j = f[j - 1];
        if (b[i] == b[j])
            ++j;
        f[i] = j;
    }
    for (int i = 0, j = 0; i < 2 * n - 1; ++i)
    {
        while (j && a[i % n] != b[j])
            j = f[j - 1];
        if (a[i % n] == b[j])
            ++j;
        if (j == n)
            return true;
    }
    return false;
}
int main()
{
    int n, m;
    cin >> n >> m;
    vector<point> a(n), b(m);
    for (point &p : a)
        read(p);
    for (point &p : b)
        read(p);
    cout << (match(code(hull(a)), code(hull(b))) ? "YES" : "NO");
}
