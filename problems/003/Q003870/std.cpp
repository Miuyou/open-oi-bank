#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
struct Node
{
    int x, y;
} a[N];
bool cmp(Node u, Node v)
{
    if (u.x != v.x)
        return u.x < v.x;
    return u.y < v.y;
}
long long f[N];
int q[N];
long long val(int i, int x)
{
    return f[i - 1] + 1LL * a[i].y * x;
}
bool bad(int i, int j, int k)
{
    return (__int128)(f[j - 1] - f[i - 1]) * (a[j].y - a[k].y) >= (__int128)(f[k - 1] - f[j - 1]) * (a[i].y - a[j].y);
}
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].x >> a[i].y;
    sort(a + 1, a + n + 1, cmp);
    int m = 0;
    for (int i = 1; i <= n; ++i)
    {
        while (m && a[m].y <= a[i].y)
            --m;
        a[++m] = a[i];
    }
    int l = 0, r = 0;
    for (int i = 1; i <= m; ++i)
    {
        while (l + 1 < r && bad(q[r - 2], q[r - 1], i))
            --r;
        q[r++] = i;
        while (l + 1 < r && val(q[l + 1], a[i].x) <= val(q[l], a[i].x))
            ++l;
        f[i] = val(q[l], a[i].x) + c;
    }
    cout << f[m];
}
