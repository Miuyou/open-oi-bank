#include <bits/stdc++.h>
using namespace std;
using Perm = vector<int>;
Perm compose(const Perm &a, const Perm &b)
{
    Perm c(a.size());
    for (int i = 0; i < (int)a.size(); ++i)
        c[i] = b[a[i]];
    return c;
}
int main()
{
    int n, m;
    cin >> n >> m;
    vector<Perm> a(m, Perm(n));
    set<Perm> all;
    for (auto &p : a)
    {
        for (int &x : p)
        {
            cin >> x;
            x--;
        }
        all.insert(p);
    }
    for (auto &p : a)
        for (auto &q : a)
            if (!all.count(compose(p, q)))
            {
                cout << "NO";
                return 0;
            }
    Perm id(n);
    iota(id.begin(), id.end(), 0);
    for (int i = 0; i < m; ++i)
    {
        Perm t = id;
        int k = 0;
        do
        {
            t = compose(t, a[i]);
            k++;
        } while (t != id);
        if (k == m)
        {
            cout << "CYCLIC " << i + 1;
            return 0;
        }
    }
    cout << "GROUP";
}
