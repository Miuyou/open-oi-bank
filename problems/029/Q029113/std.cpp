#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 200005;
ll u[N], v[N], x[N], s[N];

int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        int m, n;
        cin >> m >> n;
        for (int j = 1; j <= m; ++j)
            cin >> u[j] >> v[j];
        for (int i = 1; i <= n; ++i)
        {
            ll w;
            cin >> x[i] >> w;
            s[i] = s[i - 1] + w;
        }
        int l = 1, r = 0, L = 0, R = 0;
        ll best = 0;
        for (int j = 2; j <= m; ++j)
        {
            if (j < m && (v[j] - v[j - 1]) * (u[j + 1] - u[j]) == (v[j + 1] - v[j]) * (u[j] - u[j - 1]))
                continue;
            while (r < n && x[r + 1] <= u[j])
                ++r;
            if (l <= r && s[r] - s[l - 1] > best)
            {
                best = s[r] - s[l - 1];
                L = l;
                R = r;
            }
            while (l <= n && x[l] < u[j])
                ++l;
        }
        cout << s[n] - best << ' ' << L << ' ' << R << '\n';
    }
}
