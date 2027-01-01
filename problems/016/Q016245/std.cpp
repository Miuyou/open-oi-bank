#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long s[N], t[N];
long long sum(int l, int r)
{
    return s[r] - s[l - 1];
}
long long weighted(int l, int r)
{
    return t[r] - t[l - 1];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        s[i] = s[i - 1] + x;
        t[i] = t[i - 1] + x * i;
    }
    while (q--)
    {
        int l, r, k;
        cin >> l >> r >> k;
        int h = min(k, r - l - k + 2);
        int u = l + h - 1, v = r - h + 1;
        long long ans = weighted(l, u - 1) - (l - 1) * sum(l, u - 1);
        ans += h * sum(u, v);
        ans += (r + 1) * sum(v + 1, r) - weighted(v + 1, r);
        cout << ans << "\n";
    }
}
