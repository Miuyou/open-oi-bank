#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int t[N * 4], a[N], g[N], h[N];
vector<int> p[N];
int place(int u, int l, int r, int i)
{
    if (l == r)
    {
        t[u] = i;
        return l;
    }
    int mid = (l + r) / 2, x;
    if (t[u * 2] < h[i])
        x = place(u * 2, l, mid, i);
    else
        x = place(u * 2 + 1, mid + 1, r, i);
    t[u] = min(t[u * 2], t[u * 2 + 1]);
    return x;
}
int main()
{
    int n, s = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> h[i];
        g[i] = place(1, 0, n - 1, i);
        p[g[i]].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (a[i] & 1)
            s ^= g[i];
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = g[i] ^ s;
        if (x >= n)
            continue;
        auto &v = p[x];
        ans += 1LL * a[i] * (lower_bound(v.begin(), v.end(), i) - lower_bound(v.begin(), v.end(), h[i]));
    }
    cout << ans;
}
