#include <bits/stdc++.h>
using namespace std;
using block = vector<int>;
using chain = list<block>;
chain a[3];
int B;
chain::iterator cut(chain &s, int p)
{
    for (auto it = s.begin(); it != s.end(); ++it)
    {
        if (!p)
            return it;
        int len = it->size();
        if (p >= len)
        {
            p -= len;
            continue;
        }
        auto t = s.emplace(next(it), it->begin() + p, it->end());
        it->resize(p);
        return t;
    }
    return s.end();
}
void join(chain &s)
{
    for (auto it = s.begin(); it != s.end();)
    {
        auto t = next(it);
        if (t == s.end())
            break;
        if ((int)(it->size() + t->size()) <= B)
        {
            it->insert(it->end(), t->begin(), t->end());
            s.erase(t);
        }
        else
            it = t;
    }
}
int query(chain &s, int k)
{
    for (auto &b : s)
    {
        if (k <= (int)b.size())
            return b[k - 1];
        k -= b.size();
    }
    return 0;
}
int main()
{
    int n, q;
    cin >> n >> q;
    B = sqrt(n);
    for (int i = 1; i <= n; ++i)
    {
        if ((i - 1) % B == 0)
            a[1].emplace_back();
        a[1].back().push_back(i);
    }
    while (q--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            int l, r, p;
            scanf("%d%d%d", &l, &r, &p);
            auto u = cut(a[x], l - 1);
            auto v = cut(a[x], r);
            auto w = cut(a[3 - x], p);
            a[3 - x].splice(w, a[x], u, v);
            join(a[x]);
            join(a[3 - x]);
        }
        else
        {
            int k;
            scanf("%d", &k);
            printf("%d\n", query(a[x], k));
        }
    }
}
