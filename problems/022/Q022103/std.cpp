#include <bits/stdc++.h>
using namespace std;
const int N = (1 << 18) + 10;
int h, n, a[N], b[N], c[20];
long long cost, ans;
void solve(int l, int r, int t)
{
    if (!t)
        return;
    int m = (l + r) / 2;
    solve(l, m, t - 1);
    solve(m + 1, r, t - 1);
    long long d = cost - c[t];
    if (d >= 0)
    {
        int u = m + 1, v = m + 1;
        for (int i = l; i <= m; ++i)
        {
            while (u <= r && a[u] < a[i] - d)
                ++u;
            while (v <= r && a[v] <= a[i] + d)
                ++v;
            ans += v - u;
        }
    }
    merge(a + l, a + m + 1, a + m + 1, a + r + 1, b + l);
    copy(b + l, b + r + 1, a + l);
}
int main()
{
    cin >> h >> cost;
    n = 1 << h;
    for (int i = 1; i <= h; ++i)
        cin >> c[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    solve(1, n, h);
    cout << ans;
}
