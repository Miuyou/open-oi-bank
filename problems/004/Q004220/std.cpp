#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int h, w, c, t, a[20];
int countfix(int s)
{
    vector<int> f(t + 1);
    f[0] = 1;
    for (int i = 1; i <= s + (h * w - s) / 2; ++i)
    {
        int d = i <= s ? 1 : 2;
        vector<int> g(t + 1);
        for (int j = 0; j <= t; ++j)
            for (int k = 1; k <= c; ++k)
            {
                int v = j + d * a[k];
                if (v <= t)
                    g[v] = (g[v] + f[j]) % mod;
            }
        f.swap(g);
    }
    return f[t];
}
int main()
{
    cin >> h >> w >> c >> t;
    for (int i = 1; i <= c; ++i)
        cin >> a[i];
    long long ans = countfix(h * w);
    ans += countfix(h % 2 * w);
    ans += countfix(w % 2 * h);
    ans += countfix(h % 2 * (w % 2));
    cout << ans * 250000002 % mod << "\n";
}
