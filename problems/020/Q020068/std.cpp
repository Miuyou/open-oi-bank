#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll x[41], l[41], r[41], ans;
int n, m;
vector<ll> a;
void front(int i, ll v)
{
    if (v < l[i] || v > r[i])
        return;
    if (i == m)
    {
        a.push_back(v);
        return;
    }
    front(i + 1, x[i + 1] + v);
    front(i + 1, x[i + 1] - v);
}
void back(int i, ll low, ll high)
{
    low = max(low, l[i]);
    high = min(high, r[i]);
    if (low > high)
        return;
    if (i == m)
    {
        ans += upper_bound(a.begin(), a.end(), high) - lower_bound(a.begin(), a.end(), low);
        return;
    }
    back(i - 1, low - x[i], high - x[i]);
    back(i - 1, x[i] - high, x[i] - low);
}
int main()
{
    ll h;
    cin >> n >> h;
    for (int i = 1; i <= n; ++i)
        cin >> x[i] >> l[i] >> r[i];
    m = n / 2;
    l[0] = r[0] = h;
    front(0, h);
    sort(a.begin(), a.end());
    back(n, l[n], r[n]);
    cout << ans << "\n";
}
