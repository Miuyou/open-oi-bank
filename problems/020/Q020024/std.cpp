#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
ll x[N], w[N];
int main()
{
    int n;
    cin >> n;
    ll W = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> w[i];
        W += w[i];
    }
    ll mn = *min_element(x + 1, x + n + 1), sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        x[i] -= mn;
        sum += w[i] * x[i];
    }
    ll p = sum / W, s = sum % W;
    ll q = 0, b = 0;
    for (int i = 1; i <= n; ++i)
    {
        ll d = x[i] - p;
        ll v = d * d;
        q += v / W * w[i];
        b += v % W * w[i];
    }
    q += b / W;
    ll r = b % W * W - s * s;
    if (r < 0)
    {
        --q;
        r += W * W;
    }
    cout << q << " " << r;
}
