#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], x[N], y[N];
long long sx[N], sy[N], sxy[N];
long long solve(int l, int r)
{
    if (l == r)
        return a[l] * a[l];
    int m = (l + r) / 2, k = r - m;
    long long ans = solve(l, m) + solve(m + 1, r);
    x[0] = y[0] = a[m + 1];
    for (int j = 1; j <= k; ++j)
    {
        x[j] = max(x[j - 1], a[m + j]);
        y[j] = min(y[j - 1], a[m + j]);
        sx[j] = sx[j - 1] + x[j];
        sy[j] = sy[j - 1] + y[j];
        sxy[j] = sxy[j - 1] + x[j] * y[j];
    }
    int u = a[m], v = a[m], p = 0, q = 0;
    for (int i = m; i >= l; --i)
    {
        u = max(u, a[i]);
        v = min(v, a[i]);
        while (p < k && x[p + 1] <= u)
            ++p;
        while (q < k && y[q + 1] >= v)
            ++q;
        ans += 1LL * min(p, q) * u * v;
        if (p < q)
            ans += (sx[q] - sx[p]) * v;
        else
            ans += (sy[p] - sy[q]) * u;
        ans += sxy[k] - sxy[max(p, q)];
    }
    return ans;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    cout << solve(1, n);
}
