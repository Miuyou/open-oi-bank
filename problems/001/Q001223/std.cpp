#include <bits/stdc++.h>
using namespace std;
set<int> emptyPos;

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        emptyPos.insert(i);
    while (q--)
    {
        char op;
        int l, r;
        cin >> op >> l >> r;
        auto it = emptyPos.lower_bound(l);
        if (op == 'R')
        {
            if (it == emptyPos.end() || *it > r)
                cout << 0 << '\n';
            else
                cout << *it << '\n';
        }
        else
        {
            while (it != emptyPos.end() && *it <= r)
                it = emptyPos.erase(it);
        }
    }
}
