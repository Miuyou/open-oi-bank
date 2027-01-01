#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    int n, k;
    cin >> n >> k;
    vector<ll> f(n + 1, 1LL << 60), g(n + 1), s(n + 1);
    f[0] = 0;
    for (int h = 1; h <= k; ++h)
    {
        ll c;
        cin >> c;
        int p = 0;
        for (int i = 1; i <= n; ++i)
        {
            cin >> s[i];
            s[i] += s[i - 1];
            while (p < i && f[p] < c + s[i] - s[p])
                ++p;
            ll x = c + s[i] - s[p - 1];
            int j = x <= f[p] ? p - 1 : p;
            g[i] = min(x, f[p]);
            if (h == k)
                cout << g[i] << " " << i - j << "\n";
        }
        f.swap(g);
    }
}
