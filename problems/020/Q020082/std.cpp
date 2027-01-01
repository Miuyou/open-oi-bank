#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 100010, mod = 998244353;
ll x[N];
ll power(ll a, int b)
{
    ll ans = 1;
    while (b)
    {
        if (b & 1)
            ans = ans * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return ans;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];
    ll det = 1;
    while (m--)
    {
        char op;
        int i, j, k;
        ll c;
        cin >> op >> i;
        if (op == 'S')
        {
            cin >> j;
            swap(x[i], x[j]);
            det = mod - det;
        }
        else if (op == 'M')
        {
            cin >> c;
            det = det * c % mod;
            x[i] = x[i] * power(c, mod - 2) % mod;
        }
        else
        {
            cin >> j >> c;
            x[j] = (x[j] - c * x[i] % mod + mod) % mod;
        }
        cin >> k;
        cout << det * x[k] % mod << "\n";
    }
}
