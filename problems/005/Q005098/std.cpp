#include <bits/stdc++.h>
using namespace std;
int main()
{
    int l, q;
    cin >> l >> q;
    set<int> a = {0, l};
    multiset<int> d = {l};
    while (q--)
    {
        int x;
        cin >> x;
        auto [it, ok] = a.insert(x);
        if (ok)
        {
            int u = *prev(it), v = *next(it);
            d.erase(d.find(v - u));
            d.insert(x - u);
            d.insert(v - x);
        }
        printf("%d\n", *d.rbegin());
    }
}
