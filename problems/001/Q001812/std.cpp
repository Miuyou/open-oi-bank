#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct Edge
{
    int x, y;
    bool operator<(const Edge &b) const
    {
        if (x != b.x)
            return x < b.x;
        return y < b.y;
    }
};
Edge a[N];
int d[N], v[N];
int main()
{
    int n, m, k, cnt = 0;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (x > y)
            swap(x, y);
        ++d[x];
        if (x != y)
        {
            ++d[y];
            a[++cnt] = {x, y};
        }
    }
    for (int i = 1; i <= n; ++i)
        v[i] = d[i];
    sort(v + 1, v + n + 1);
    int l = 1, r = n;
    long long ans = 0;
    while (l < r)
    {
        if (v[l] + v[r] >= k)
        {
            ans += r - l;
            --r;
        }
        else
            ++l;
    }
    sort(a + 1, a + cnt + 1);
    for (int i = 1, j; i <= cnt; i = j)
    {
        j = i + 1;
        while (j <= cnt && a[i].x == a[j].x && a[i].y == a[j].y)
            ++j;
        int z = d[a[i].x] + d[a[i].y];
        if (z >= k && z - (j - i) < k)
            --ans;
    }
    cout << ans;
}
