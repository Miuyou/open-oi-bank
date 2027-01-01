#include <bits/stdc++.h>
using namespace std;
multiset<int> a, d;
void add(int x)
{
    auto it = a.lower_bound(x);
    if (it != a.end())
        d.insert(*it ^ x);
    if (it != a.begin())
    {
        int y = *prev(it);
        if (it != a.end())
            d.erase(d.find(y ^ *it));
        d.insert(y ^ x);
    }
    a.insert(x);
}
void del(int x)
{
    auto it = a.find(x), r = next(it);
    if (r != a.end())
        d.erase(d.find(*r ^ x));
    if (it != a.begin())
    {
        int y = *prev(it);
        d.erase(d.find(y ^ x));
        if (r != a.end())
            d.insert(y ^ *r);
    }
    a.erase(it);
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int op, x;
        cin >> op;
        if (op == 3)
            cout << *d.begin() << "\n";
        else
        {
            cin >> x;
            if (op == 1)
                add(x);
            else
                del(x);
        }
    }
}
