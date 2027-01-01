#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
const ll mod = 1000000007;
ll u[N], v[N], l[N], r[N], x[N];
ll dot(ll a[], ll b[], int n)
{
    ll s = 0;
    for (int i = 1; i <= n; ++i)
        s = (s + a[i] * b[i]) % mod;
    return s;
}
void add(ll a[], ll b[], int n, ll c)
{
    for (int i = 1; i <= n; ++i)
        a[i] = (a[i] + c * b[i]) % mod;
}
int main()
{
    int n, m, k, q;
    cin >> n >> m >> k >> q;
    for (int i = 1; i <= n; ++i)
        cin >> u[i];
    for (int i = 1; i <= k; ++i)
        cin >> v[i];
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            ll a;
            cin >> a;
            l[j] = (l[j] + u[i] * a) % mod;
        }
    }
    for (int j = 1; j <= m; ++j)
    {
        for (int h = 1; h <= k; ++h)
        {
            ll b;
            cin >> b;
            r[j] = (r[j] + b * v[h]) % mod;
        }
    }
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            for (int i = 1; i <= n; ++i)
                cin >> x[i];
            ll c = dot(u, x, n);
            for (int j = 1; j <= m; ++j)
                cin >> x[j];
            add(l, x, m, c);
        }
        else
        {
            for (int j = 1; j <= m; ++j)
                cin >> x[j];
            ll c = 0;
            for (int h = 1; h <= k; ++h)
            {
                ll y;
                cin >> y;
                c = (c + y * v[h]) % mod;
            }
            add(r, x, m, c);
        }
        cout << dot(l, r, m) << "\n";
    }
}
