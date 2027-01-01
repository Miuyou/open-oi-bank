#include <bits/stdc++.h>
using namespace std;
long long s[200010];
map<long long, vector<int>> pos;
int query(long long x, int l, int r)
{
    auto p = pos.find(x);
    if (p == pos.end())
        return 0;
    auto &a = p->second;
    return lower_bound(a.begin(), a.end(), r) - lower_bound(a.begin(), a.end(), l);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
        pos[2 * s[i]].push_back(i);
    }
    while (q--)
    {
        int l, r;
        long long d;
        cin >> l >> r >> d;
        long long x = s[l - 1] + s[r];
        int ans = query(x + d, l, r);
        if (d)
            ans += query(x - d, l, r);
        cout << ans << "\n";
    }
}
