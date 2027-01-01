#include <bits/stdc++.h>
using namespace std;
set<long long> a;
multiset<long long> d;
void add(long long x)
{
    auto [i, ok] = a.insert(x);
    if (!ok)
        return;
    auto j = next(i);
    if (i != a.begin())
        d.insert(x - *prev(i));
    if (j != a.end())
        d.insert(*j - x);
    if (i != a.begin() && j != a.end())
        d.erase(d.find(*j - *prev(i)));
}
void del(long long x)
{
    auto i = a.find(x);
    if (i == a.end())
        return;
    auto j = next(i);
    if (i != a.begin())
        d.erase(d.find(x - *prev(i)));
    if (j != a.end())
        d.erase(d.find(*j - x));
    if (i != a.begin() && j != a.end())
        d.insert(*j - *prev(i));
    a.erase(i);
}
int main()
{
    int n, q;
    long long x;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x;
        add(x);
    }
    while (q--)
    {
        int t;
        cin >> t >> x;
        if (t == 1)
            add(x);
        else
            del(x);
        if (a.size() < 3)
            puts("0");
        else
            printf("%lld\n", *a.rbegin() - *a.begin() - *d.rbegin());
    }
}
