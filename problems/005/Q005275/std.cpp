#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, q, b, a[N];
long long ans[N];
struct query
{
    int x, y, id;
    bool operator<(const query &u) const
    {
        if (x / b != u.x / b)
            return x / b < u.x / b;
        return x / b % 2 ? y > u.y : y < u.y;
    }
} v[N];
int k, c[2][1 << 18];
long long sum;
void add(int i, int d)
{
    sum += d * c[(i & 1) ^ 1][a[i] ^ k];
    c[i & 1][a[i]] += d;
}
int main()
{
    cin >> n >> q >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i] ^= a[i - 1];
    }
    b = sqrt(n);
    for (int i = 1; i <= q; ++i)
    {
        cin >> v[i].x >> v[i].y;
        --v[i].x;
        v[i].id = i;
    }
    sort(v + 1, v + q + 1);
    int l = 0, r = -1;
    for (int i = 1; i <= q; ++i)
    {
        int x = v[i].x, y = v[i].y;
        while (l > x)
            add(--l, 1);
        while (r < y)
            add(++r, 1);
        while (l < x)
            add(l++, -1);
        while (r > y)
            add(r--, -1);
        ans[v[i].id] = sum;
    }
    for (int i = 1; i <= q; ++i)
    {
        cout << ans[i] << '\n';
    }
}
