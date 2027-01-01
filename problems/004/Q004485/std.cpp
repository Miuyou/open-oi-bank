#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N];
long long K;
long long calc(int u, int du, int n, int v, int dv, int m, bool eq)
{
    vector<long long> t(m);
    for (int i = 0; i < m; ++i)
        t[i] = (i ? t[i - 1] : 0) + a[v + dv * i];
    auto w = t;
    sort(w.begin(), w.end());
    w.erase(unique(w.begin(), w.end()), w.end());
    int d = w.size(), j = 0, h = 0;
    vector<int> f(d + 1);
    long long ans = 0, s = 0;
    for (int i = 0; i < n; ++i)
    {
        int p = u + du * i;
        h = max(h, b[p]);
        s += a[p];
        while (j < m)
        {
            int q = v + dv * j;
            if (b[q] > h || (!eq && b[q] == h))
                break;
            int x = lower_bound(w.begin(), w.end(), t[j]) - w.begin() + 1;
            for (; x <= d; x += x & -x)
                ++f[x];
            ++j;
        }
        int x = lower_bound(w.begin(), w.end(), K + h - s) - w.begin();
        ans += j;
        for (; x; x -= x & -x)
            ans -= f[x];
    }
    return ans;
}
long long solve(int l, int r)
{
    if (l == r)
        return 1LL * a[l] - b[l] >= K;
    int m = (l + r) / 2;
    long long ans = solve(l, m) + solve(m + 1, r);
    ans += calc(m, -1, m - l + 1, m + 1, 1, r - m, true);
    ans += calc(m + 1, 1, r - m, m, -1, m - l + 1, false);
    return ans;
}
int main()
{
    int n;
    cin >> n >> K;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    cout << solve(1, n);
}
