#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], g[18][N];
int main()
{
    int n, q;
    long long b;
    cin >> n >> q >> b;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int r = 1;
    long long sum = 0;
    deque<int> d;
    for (int l = 1; l <= n; ++l)
    {
        while (r <= n)
        {
            int best = d.empty() ? a[r] : max(a[r], a[d.front()]);
            if (sum + a[r] - best > b)
                break;
            while (!d.empty() && a[d.back()] <= a[r])
                d.pop_back();
            d.push_back(r);
            sum += a[r++];
        }
        g[0][l] = r;
        sum -= a[l];
        if (d.front() == l)
            d.pop_front();
    }
    g[0][n + 1] = n + 1;
    for (int j = 1; j < 18; ++j)
    {
        for (int i = 1; i <= n + 1; ++i)
            g[j][i] = g[j - 1][g[j - 1][i]];
    }
    while (q--)
    {
        int l, v;
        cin >> l >> v;
        int ans = 1;
        for (int j = 17; j >= 0; --j)
        {
            if (g[j][l] <= v)
            {
                l = g[j][l];
                ans += 1 << j;
            }
        }
        cout << ans << "\n";
    }
}
