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
int n;
point a[200005];
bool check()
{
    rotate(a, min_element(a, a + n), a + n);
    if (cross(a[0], a[1], a[2]) < 0)
        reverse(a + 1, a + n);
    for (int i = 1; i < n - 1; ++i)
        if (cross(a[0], a[i], a[i + 1]) <= 0)
            return false;
    for (int i = 0; i < n; ++i)
        if (cross(a[i], a[(i + 1) % n], a[(i + 2) % n]) <= 0)
            return false;
    return true;
}
int main()
{
    cin >> n;
    for (int i = 0; i < n; ++i)
        read(a[i]);
    cout << (check() ? "YES" : "NO");
}
