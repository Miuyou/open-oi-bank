#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, a[N];
map<int, set<int>> pos;
long long ans;
long long cost(int p, int c)
{
    auto &s = pos[c];
    auto it = s.lower_bound(p);
    int l = it == s.begin() ? 0 : *prev(it);
    int r = it == s.end() ? n + 1 : *it;
    return 1LL * (p - l) * (r - p);
}
void put(int p, int c)
{
    ans += cost(p, c);
    pos[c].insert(p);
    a[p] = c;
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c;
        put(i, c);
    }
    while (q--)
    {
        int p, c;
        cin >> p >> c;
        pos[a[p]].erase(p);
        ans -= cost(p, a[p]);
        put(p, c);
        cout << ans << "\n";
    }
}
