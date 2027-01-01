#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct disk
{
    long long x, y, r;
    int id;
    bool operator<(const disk &b) const
    {
        return x < b.x;
    }
} a[N];
long long w;
int p[N];
bool ok[N];
bool cmp(int i, int j)
{
    return a[i].y < a[j].y;
}
void solve(int l, int r)
{
    if (l == r)
        return;
    int mid = (l + r) / 2;
    solve(l, mid);
    solve(mid + 1, r);
    int m = 0;
    for (int i = l; i <= r; ++i)
        if (abs(a[i].x - a[mid].x) <= w)
            p[m++] = i;
    sort(p, p + m, cmp);
    for (int i = 0; i < m; ++i)
    {
        int u = p[i];
        for (int j = i + 1; j < m; ++j)
        {
            int v = p[j];
            long long y = a[v].y - a[u].y;
            if (y > w)
                break;
            if (!y || (u <= mid) == (v <= mid))
                continue;
            long long x = a[v].x - a[u].x, s = a[u].r + a[v].r;
            if (x * x + y * y == s * s)
                ok[a[v].id] = 1;
        }
    }
}
int main()
{
    int n;
    long long R;
    cin >> n >> R;
    w = 4 * R;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].x >> a[i].y >> a[i].r;
        a[i].id = i;
    }
    sort(a + 1, a + n + 1);
    solve(1, n);
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
        cnt += !ok[i];
    cout << cnt << "\n";
    for (int i = 1; i <= n; ++i)
        if (!ok[i])
            cout << i << (--cnt ? " " : "\n");
}
