#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, k, q, a[N];
set<pair<int, int>> l, r;
long long s, t;
void fillone()
{
    auto p = *r.begin();
    r.erase(r.begin());
    l.insert(p);
    s -= p.first;
    t += p.second;
}
void removeone(pair<int, int> p)
{
    l.erase(p);
    s += p.first;
    t -= p.second;
}
int main()
{
    cin >> n >> k >> q;
    for (int i = 1; i <= n; ++i)
        r.insert({0, i});
    for (int i = 1; i <= k; ++i)
        fillone();
    while (q--)
    {
        int x, w;
        cin >> x >> w;
        pair<int, int> u = {-a[x], x};
        if (l.count(u))
            removeone(u);
        else
            r.erase(u);
        a[x] = w;
        r.insert({-w, x});
        if ((int)l.size() == k && *l.rbegin() > *r.begin())
        {
            auto p = *l.rbegin();
            removeone(p);
            r.insert(p);
        }
        if ((int)l.size() < k)
            fillone();
        cout << s << " " << t << "\n";
    }
}
