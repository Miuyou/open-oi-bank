#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
int s[N], a[N];
ll p[N];
int width(int i, int r)
{
    return (a[i] - r % a[i]) % a[i] + s[i];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int b;
        cin >> b >> a[i];
        s[i] = (b + 7) / 8;
        p[i] = p[i - 1] + width(i, p[i - 1] % 8);
    }
    ll f[8], g[8], best = LLONG_MAX;
    for (int r = 0; r < 8; ++r)
        f[r] = (8 - r) % 8;
    int cnt = 0;
    for (int i = n; i >= 1; --i)
    {
        ll v = p[i - 1] + f[p[i - 1] % 8];
        if (v < best)
        {
            best = v;
            cnt = 0;
        }
        if (v == best)
            ++cnt;
        for (int r = 0; r < 8; ++r)
        {
            int w = width(i, r);
            g[r] = w + f[(r + w) % 8];
        }
        copy(g, g + 8, f);
    }
    cout << best << " " << cnt << "\n";
}
