#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int f[N], g[N];
int main()
{
    string s, w;
    cin >> s >> w;
    int n = s.size(), m = w.size();
    for (int i = 1; i <= n; ++i)
    {
        f[i] = f[i - 1];
        if (f[i] < m && s[i - 1] == w[f[i]])
            ++f[i];
    }
    for (int i = n; i >= 1; --i)
    {
        g[i] = g[i + 1];
        if (g[i] < m && s[i - 1] == w[m - 1 - g[i]])
            ++g[i];
    }
    int r = 0, best = 0;
    long long ans = 0;
    for (int l = 1; l <= n; ++l)
    {
        r = max(r, l - 1);
        while (r < n && f[l - 1] + g[r + 2] >= m)
            ++r;
        ans += r - l + 1;
        best = max(best, r - l + 1);
    }
    cout << ans << " " << best;
}
