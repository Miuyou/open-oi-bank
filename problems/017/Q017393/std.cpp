#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll bad = -(1LL << 60);
struct Plan
{
    int p, x, u, y, v;
} a[31][2];
int main()
{
    int n, b;
    cin >> n >> b;
    for (int i = 1; i <= n; ++i)
        for (auto &s : a[i])
            cin >> s.p >> s.x >> s.u >> s.y >> s.v;
    vector<ll> f(b + 1), g(b + 1);
    for (int i = n; i >= 1; --i)
    {
        ll k = 1LL << (n - i);
        fill(g.begin(), g.end(), bad);
        for (int j = 0; j <= b; ++j)
        {
            for (auto [p, x, u, y, v] : a[i])
            {
                ll t = 0;
                if (p)
                {
                    if (j < x || f[j - x] == bad)
                        continue;
                    t += p * (k * u + f[j - x]);
                }
                if (p < 2)
                {
                    if (j < y || f[j - y] == bad)
                        continue;
                    t += (2 - p) * (k * v + f[j - y]);
                }
                g[j] = max(g[j], t);
            }
        }
        f.swap(g);
    }
    if (f[b] == bad)
        cout << "Impossible";
    else
        cout << f[b];
}
