#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int t[N], T;
set<int> can;
struct Team
{
    int l, r, c;
    bool operator<(const Team &b) const
    {
        return r < b.r;
    }
} a[N];
int sum(int x)
{
    int s = 0;
    for (; x; x -= x & -x)
        s += t[x];
    return s;
}
int main()
{
    int n, ans = 0;
    string s;
    cin >> T >> n >> s;
    for (int i = 1; i <= T; ++i)
        if (s[i - 1] == '.')
            can.insert(i);
    for (int i = 1; i <= n; ++i)
        scanf("%d%d%d", &a[i].l, &a[i].r, &a[i].c);
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        auto [l, r, c] = a[i];
        int need = c - sum(r) + sum(l - 1);
        while (need > 0)
        {
            auto it = can.upper_bound(r);
            if (it == can.begin() || *prev(it) < l)
            {
                cout << -1;
                return 0;
            }
            --it;
            for (int j = *it; j <= T; j += j & -j)
                t[j]++;
            can.erase(it);
            --need;
            ++ans;
        }
    }
    cout << ans;
}
