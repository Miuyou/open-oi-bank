#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct point
{
    long long x, y;
    bool operator<(const point &b) const
    {
        return x < b.x;
    }
} a[N];
int id[N], tmp[N], c[N], cnt;
long long d, ans;
bool used[N];
bool cmp(int i, int j)
{
    return a[i].y < a[j].y;
}
bool solve(int l, int r)
{
    if (l == r)
    {
        id[l] = l;
        return 1;
    }
    int mid = (l + r) / 2;
    if (!solve(l, mid) || !solve(mid + 1, r))
        return 0;
    merge(id + l, id + mid + 1, id + mid + 1, id + r + 1, tmp + l, cmp);
    int m = 0;
    for (int i = l; i <= r; ++i)
    {
        id[i] = tmp[i];
        if (abs(a[id[i]].x - a[mid].x) < d)
            c[m++] = id[i];
    }
    for (int i = 0; i < m; ++i)
    {
        int u = c[i];
        for (int j = i + 1; j < m; ++j)
        {
            int v = c[j];
            long long y = a[v].y - a[u].y;
            if (y >= d)
                break;
            if ((u <= mid) == (v <= mid))
                continue;
            long long x = a[v].x - a[u].x, s = x * x + y * y;
            if (s >= d * d)
                continue;
            if (used[u] || used[v])
                return 0;
            used[u] = used[v] = 1;
            ++cnt;
            ans += s;
        }
    }
    return 1;
}
int main()
{
    int n;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].x >> a[i].y;
    sort(a + 1, a + n + 1);
    if (!solve(1, n))
        cout << "-1\n";
    else
        cout << cnt << " " << ans << "\n";
}
