#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using It = map<int, int>::iterator;
const int N = 200010;
map<int, int> s;
ll cnt[N], ans;
It split(int p)
{
    auto r = s.lower_bound(p);
    if (r->first == p)
        return r;
    auto l = prev(r);
    ans += 1LL * (p - l->first) * (r->first - p);
    return s.emplace(p, l->second).first;
}
It join(It l)
{
    auto r = next(l);
    ans -= 1LL * (r->first - l->first) * (next(r)->first - r->first);
    s.erase(r);
    return l;
}
int main()
{
    int n, q, last = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c;
        if (c != last)
            s[i] = c;
        ans += cnt[c] - (i - s.rbegin()->first);
        ++cnt[c];
        last = c;
    }
    s[n + 1] = 0;
    while (q--)
    {
        int l, r, c;
        cin >> l >> r >> c;
        auto a = split(l), b = split(r + 1);
        while (a != b)
        {
            int x = a->second, d = next(a)->first - a->first;
            cnt[x] -= d;
            ans -= cnt[x] * d;
            a = s.erase(a);
        }
        ans += cnt[c] * (r - l + 1);
        cnt[c] += r - l + 1;
        auto it = s.emplace(l, c).first;
        if (it != s.begin() && prev(it)->second == c)
            it = join(prev(it));
        if (next(it)->second == c)
            join(it);
        cout << ans << "\n";
    }
}
