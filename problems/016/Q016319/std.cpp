#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
struct node
{
    int x, y, z;
} a[N];
int n, b[N], c[N];
long long s[N], t[N];
void add(int i, long long v)
{
    for (; i <= n; i += i & -i)
    {
        ++c[i];
        s[i] = (s[i] + v) % mod;
        t[i] = (t[i] + v * v) % mod;
    }
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].x >> a[i].y >> a[i].z;
        b[i] = a[i].y;
    }
    sort(b + 1, b + n + 1);
    int m = unique(b + 1, b + n + 1) - b - 1;
    for (int i = 1; i <= n; ++i)
        a[i].y = lower_bound(b + 1, b + m + 1, a[i].y) - b;
    sort(a + 1, a + n + 1, [](node x, node y)
         { return x.x > y.x; });
    long long cnt = 0, ans = 0;
    for (int l = 1, r; l <= n; l = r)
    {
        r = l;
        while (r <= n && a[r].x == a[l].x)
        {
            long long h = 0, u = 0, v = 0;
            for (int i = a[r].y; i; i -= i & -i)
            {
                h += c[i];
                u = (u + s[i]) % mod;
                v = (v + t[i]) % mod;
            }
            cnt += h * (h - 1) / 2;
            ans = (ans + h * v - u * u) % mod;
            ++r;
        }
        for (int i = l; i < r; ++i)
            add(a[i].y, a[i].z);
    }
    cout << cnt << " " << (ans + mod) % mod;
}
