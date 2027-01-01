#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 310;
int n, m;
ll c[N * 2], a[N], v[N * 2];
ll pairs_count(ll x)
{
    return x * (x - 1) / 2;
}
bool check(int p)
{
    copy(c, c + 2 * m + 1, v);
    int l = 1, r = n;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (pairs_count(mid) >= c[2 * p])
            r = mid;
        else
            l = mid + 1;
    }
    if (pairs_count(l) != c[2 * p])
        return false;
    a[p] = l;
    v[2 * p] = 0;
    ll total = l;
    for (int i = p + 1; i <= m; ++i)
    {
        if (v[p + i] < 0 || v[p + i] % a[p])
            return false;
        a[i] = v[p + i] / a[p];
        total += a[i];
        if (total > n)
            return false;
        for (int j = p; j < i; ++j)
            v[i + j] -= a[i] * a[j];
        v[2 * i] -= pairs_count(a[i]);
    }
    if (total != n)
        return false;
    for (int i = 0; i <= 2 * m; ++i)
    {
        if (v[i])
            return false;
    }
    return true;
}
int main()
{
    cin >> n >> m;
    for (int i = 0; i <= 2 * m; ++i)
        cin >> c[i];
    int ans = 0;
    for (int p = 0; p <= m; ++p)
        ans += check(p);
    cout << ans << "\n";
}
