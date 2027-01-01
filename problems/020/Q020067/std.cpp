#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int n, m;
ll a[40], ans;
vector<ll> v;
void forward_search(int i, ll h)
{
    if (h < 0)
        return;
    if (i > m)
    {
        v.push_back(h);
        return;
    }
    forward_search(i + 1, h + a[i]);
    forward_search(i + 1, h - a[i]);
}
void backward_search(int i, ll h)
{
    if (h < 0)
        return;
    if (i == m)
    {
        ans += upper_bound(v.begin(), v.end(), h) - lower_bound(v.begin(), v.end(), h);
        return;
    }
    backward_search(i - 1, h + a[i]);
    backward_search(i - 1, h - a[i]);
}
int main()
{
    ll h;
    cin >> n >> h;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    m = n / 2;
    forward_search(1, 0);
    sort(v.begin(), v.end());
    backward_search(n, h);
    cout << ans << "\n";
}
