#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    int x, y, z, i;
    bool operator<(const node &a) const
    {
        return x == a.x ? abs(i) < abs(a.i) : x < a.x;
    }
} v[N * 3];
int y[N], c[N], cnt[N];
long long s[N], ans[N];
void get(int id, int p, int d)
{
    for (; p; p -= p & -p)
    {
        cnt[id] += d * c[p];
        ans[id] += d * s[p];
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> v[i].x >> v[i].y >> v[i].z;
        y[i] = v[i].y;
    }
    for (int i = 1; i <= q; ++i)
    {
        int l, r, b, t;
        cin >> l >> r >> b >> t;
        v[n + i] = {r, b, t, i};
        v[n + q + i] = {l - 1, b, t, -i};
    }
    sort(y + 1, y + n + 1);
    sort(v + 1, v + n + 2 * q + 1);
    for (int i = 1; i <= n + 2 * q; ++i)
    {
        int p = lower_bound(y + 1, y + n + 1, v[i].y) - y;
        if (!v[i].i)
        {
            for (int j = p; j <= n; j += j & -j)
            {
                ++c[j];
                s[j] += v[i].z;
            }
        }
        else
        {
            int d = v[i].i > 0 ? 1 : -1, id = abs(v[i].i);
            int k = upper_bound(y + 1, y + n + 1, v[i].z) - y - 1;
            get(id, k, d);
            get(id, p - 1, -d);
        }
    }
    for (int i = 1; i <= q; ++i)
        cout << cnt[i] << ' ' << ans[i] << '\n';
}
