#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N], x[N], y[N], best;
long long solve(int l, int r)
{
    if (l == r)
    {
        if (a[l] == b[l])
            best = max(best, 1);
        return a[l] == b[l];
    }
    int m = (l + r) / 2, k = r - m;
    long long ans = solve(l, m) + solve(m + 1, r);
    x[0] = a[m + 1];
    y[0] = b[m + 1];
    for (int j = 1; j <= k; ++j)
    {
        x[j] = min(x[j - 1], a[m + j]);
        y[j] = max(y[j - 1], b[m + j]);
    }
    int u = a[m], v = b[m], p = k, q = k;
    for (int i = m; i >= l; --i)
    {
        u = min(u, a[i]);
        v = max(v, b[i]);
        while (p && max(v, y[p]) >= min(u, x[p]))
            --p;
        while (q && max(v, y[q]) > min(u, x[q]))
            --q;
        ans += q - p;
        if (q > p)
            best = max(best, m + q - i + 1);
    }
    return ans;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    long long ans = solve(1, n);
    cout << ans << " " << best;
}
