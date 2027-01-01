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
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
point p[200005];
int id[200005], n;
bool cmp(int i, int j)
{
    point o = p[id[0]];
    long long d = cross(o, p[i], p[j]);
    if (d)
        return d > 0;
    return dis(o, p[i]) < dis(o, p[j]);
}
bool check()
{
    int s = id[0];
    point o = p[s];
    sort(id + 1, id + n, cmp);
    int k = n - 1;
    while (k > 1 && cross(o, p[id[k - 1]], p[id[n - 1]]) == 0)
        --k;
    if (k == 1)
        return false;
    reverse(id + k, id + n);
    for (int i = 1; i < k - 1; ++i)
        if (!cross(o, p[id[i]], p[id[i + 1]]) && cross(o, p[id[1]], p[id[i]]))
            return false;
    for (int i = 0; i < n; ++i)
        if (cross(p[id[i]], p[id[(i + 1) % n]], p[id[(i + 2) % n]]) < 0)
            return false;
    return true;
}
int main()
{
    cin >> n;
    for (int i = 0; i < n; ++i)
        read(p[i]), id[i] = i;
    swap(id[0], id[min_element(p, p + n) - p]);
    if (!check())
        cout << "NO";
    else
        for (int i = 0; i < n; ++i)
            printf("%d%c", id[i] + 1, i + 1 == n ? '\n' : ' ');
}
