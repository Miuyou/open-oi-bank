#include <bits/stdc++.h>
using namespace std;
struct box
{
    int w, t, a;
    bool operator<(const box &b) const { return t < b.t; }
} a[2010];
long long f[10010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].w >> a[i].t >> a[i].a;
    sort(a + 1, a + n + 1);
    fill(f + 1, f + m + 1, -1);
    long long ans = LLONG_MIN;
    for (int i = 1; i <= n; ++i)
        for (int j = m; j >= a[i].w; --j)
        {
            int x = j - a[i].w;
            if (f[x] < 0)
                continue;
            long long v = f[x] + a[i].a;
            ans = max(ans, v - 1LL * j * a[i].t);
            f[j] = max(f[j], v);
        }
    if (ans == LLONG_MIN)
        cout << "NONE";
    else
        cout << ans;
}
