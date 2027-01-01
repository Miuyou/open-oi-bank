#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int M = 200000;
bool bad[M + 1];
int cnt[M + 1];
ll query(int a, int b)
{
    ll ans = 0;
    for (int l = 1, r; l <= min(a, b); l = r + 1)
    {
        int u = a / l, v = b / l;
        r = min(a / u, b / v);
        ans += 1LL * u * v * (cnt[r] - cnt[l - 1]);
    }
    return ans;
}
int main()
{
    for (int i = 2; i <= M / i; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= M; j += i)
            bad[j] = true;
    }
    for (int i = 2; i <= M; ++i)
        cnt[i] = cnt[i - 1] + !bad[i];
    int q;
    cin >> q;
    while (q--)
    {
        int l, r, u, v;
        cin >> l >> r >> u >> v;
        cout << query(r, v) - query(l - 1, v) - query(r, u - 1) + query(l - 1, u - 1) << "\n";
    }
}
