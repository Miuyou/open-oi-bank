#include <bits/stdc++.h>
using namespace std;
using ll = long long;
class Roster
{
    struct Data
    {
        ll cnt = 0, sum = 0, sq = 0;
        ll value() const
        {
            return cnt * sq - sum * sum;
        }
        void add(ll w, int d)
        {
            cnt += d;
            sum += d * w;
            sq += d * w * w;
        }
    };
    int last;
    ll total = 0;
    vector<int> id, at, score, fa, sz;
    vector<Data> a;
    int root(int x)
    {
        if (fa[x] == x)
            return x;
        return fa[x] = root(fa[x]);
    }

public:
    Roster(int n, int q, const vector<int> &c, const vector<int> &w) : last(n), id(n + 1), at(c), score(w), fa(n + q + 1), sz(n + q + 1, 1), a(n + q + 1)
    {
        for (int i = 1; i <= n; ++i)
        {
            id[i] = fa[i] = i;
            a[c[i]].add(w[i], 1);
        }
        for (int i = 1; i <= n; ++i)
            total += a[i].value();
    }
    void transfer(int i, int c)
    {
        int x = root(at[i]), y = id[c];
        if (x == y)
            return;
        total -= a[x].value() + a[y].value();
        a[x].add(score[i], -1);
        a[y].add(score[i], 1);
        at[i] = y;
        total += a[x].value() + a[y].value();
    }
    void combine(int x, int y)
    {
        if (x == y)
            return;
        int u = id[x], v = id[y];
        total -= a[u].value() + a[v].value();
        if (sz[u] < sz[v])
            swap(u, v);
        fa[v] = u;
        sz[u] += sz[v];
        a[u].cnt += a[v].cnt;
        a[u].sum += a[v].sum;
        a[u].sq += a[v].sq;
        total += a[u].value();
        id[y] = u;
        ++last;
        fa[last] = id[x] = last;
    }
    ll answer() const
    {
        return total;
    }
};
int main()
{
    int n, q;
    cin >> n >> q;
    vector<int> c(n + 1), w(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    Roster book(n, q, c, w);
    while (q--)
    {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1)
            book.transfer(x, y);
        else
            book.combine(x, y);
        cout << book.answer() << "\n";
    }
}
