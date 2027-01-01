#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Tower
{
    int x, h, c, id;
    bool operator<(const Tower &b) const
    {
        return h > b.h;
    }
};
Tower a[N];
set<int> s[2];
int ans[N];
int query(int x)
{
    int best = INT_MAX;
    for (int c = 0; c <= 1; ++c)
    {
        auto l = s[c].lower_bound(x), r = s[c ^ 1].upper_bound(x);
        if (l != s[c].begin() && r != s[c ^ 1].end())
            best = min(best, *r - *prev(l));
    }
    return best == INT_MAX ? -1 : best;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].x >> a[i].h >> a[i].c;
        a[i].id = i;
    }
    sort(a + 1, a + n + 1);
    for (int l = 1, r; l <= n; l = r)
    {
        r = l;
        while (r <= n && a[r].h == a[l].h)
            ++r;
        for (int i = l; i < r; ++i)
            ans[a[i].id] = query(a[i].x);
        for (int i = l; i < r; ++i)
            s[a[i].c].insert(a[i].x);
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
