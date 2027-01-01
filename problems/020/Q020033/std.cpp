#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010, mod = 1000000007;
int n;
char op[N];
ll k[N], x[N], s[N];
ll run(ll z)
{
    int t = 1;
    x[t] = z;
    s[t] = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (op[i] == 'A')
            s[t] = (s[t] + k[i] * x[t]) % mod;
        else if (op[i] == 'C')
        {
            x[t + 1] = (s[t] + k[i]) % mod;
            s[++t] = 0;
        }
        else
        {
            ll v = (x[t] - s[t] + mod) % mod;
            --t;
            if (!t)
                return v;
            s[t] = (s[t] + v) % mod;
        }
    }
    return 0;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> op[i];
        if (op[i] != 'R')
            cin >> k[i];
    }
    ll b = run(0), a = (run(1) - b + mod) % mod;
    for (int i = 1; i <= q; ++i)
    {
        ll z;
        cin >> z;
        cout << (a * z + b) % mod << (i == q ? '\n' : ' ');
    }
}
