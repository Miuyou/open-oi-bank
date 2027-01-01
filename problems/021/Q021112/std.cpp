#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
struct Event
{
    int t, op, id;
} a[N * 2];
bool cmp(Event x, Event y)
{
    if (x.t != y.t)
        return x.t < y.t;
    return x.op < y.op;
}
int c[N], f[N], g[N], sum[N], only[N];
map<pair<int, int>, int> cnt;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r >> c[i];
        a[i] = {l, 1, i};
        a[i + n] = {r, 0, i};
    }
    sort(a + 1, a + 2 * n + 1, cmp);
    int best = 0;
    for (int j = 1; j <= 2 * n; ++j)
    {
        int i = a[j].id;
        if (a[j].op == 1)
        {
            int d = best;
            if (d && only[d] == c[i])
                --d;
            f[i] = d + 1;
            g[i] = d ? (sum[d] - cnt[{d, c[i]}] + mod) % mod : 1;
        }
        else
        {
            int d = f[i];
            best = max(best, d);
            sum[d] = (sum[d] + g[i]) % mod;
            int &v = cnt[{d, c[i]}];
            v = (v + g[i]) % mod;
            if (!only[d])
                only[d] = c[i];
            else if (only[d] != c[i])
                only[d] = -1;
        }
    }
    cout << best << " " << sum[best] << "\n";
}
