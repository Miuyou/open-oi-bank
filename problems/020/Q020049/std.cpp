#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 100010;
const ll mod = 1000000007;
int d[N];
vector<ll> l[N], r[N], a[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 0; i <= n; ++i)
    {
        cin >> d[i];
        l[i].resize(d[i]);
        r[i].resize(d[i]);
    }
    for (ll &x : l[0])
        cin >> x;
    for (ll &x : r[n])
        cin >> x;
    for (int i = 1; i <= n; ++i)
    {
        a[i].resize(d[i - 1] * d[i]);
        for (int h = 0; h < d[i - 1]; ++h)
        {
            for (int j = 0; j < d[i]; ++j)
            {
                ll &x = a[i][h * d[i] + j];
                cin >> x;
                l[i][j] = (l[i][j] + l[i - 1][h] * x) % mod;
            }
        }
    }
    for (int i = n; i >= 1; --i)
    {
        for (int h = 0; h < d[i - 1]; ++h)
        {
            for (int j = 0; j < d[i]; ++j)
            {
                ll x = a[i][h * d[i] + j];
                r[i - 1][h] = (r[i - 1][h] + x * r[i][j]) % mod;
            }
        }
    }
    ll sum = 0;
    for (int i = 0; i < d[0]; ++i)
        sum = (sum + l[0][i] * r[0][i]) % mod;
    while (q--)
    {
        int i, j;
        cin >> i >> j;
        --j;
        cout << (sum - l[i][j] * r[i][j] % mod + mod) % mod << "\n";
    }
}
