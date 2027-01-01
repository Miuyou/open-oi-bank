#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Box
{
    int w, c, id;
} a[N];
long long b[N], f[N], ans[N];
bool cmp(Box x, Box y)
{
    return x.w + x.c < y.w + y.c;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].w >> a[i].c;
        a[i].id = i;
    }
    sort(a + 1, a + n + 1, cmp);
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        b[i] = a[i].c - s;
        s += a[i].w;
    }
    f[n] = b[n];
    for (int i = n - 1; i >= 1; --i)
        f[i] = min(f[i + 1], b[i]);
    long long mn = b[1];
    for (int i = 1; i <= n; ++i)
    {
        long long h = a[i].c;
        if (i > 1)
            h = min(h, mn - a[i].w);
        if (i < n)
            h = min(h, f[i + 1]);
        ans[a[i].id] = max(-1LL, h);
        mn = min(mn, b[i]);
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
