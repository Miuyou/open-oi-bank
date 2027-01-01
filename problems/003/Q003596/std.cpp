#include <bits/stdc++.h>
using namespace std;
struct Query
{
    int l, r, id, block;
    bool operator<(const Query &other) const
    {
        if (block != other.block)
            return block < other.block;
        if (r != other.r)
            return block % 2 ? r > other.r : r < other.r;
        return id < other.id;
    }
};
int main()
{
    int n, q, b, u, v;
    cin >> n >> q >> b >> u >> v;
    vector<Query> a(q);
    for (int i = 0; i < q; ++i)
    {
        cin >> a[i].l >> a[i].r;
        a[i].id = i + 1;
        a[i].block = (a[i].l - 1) / b;
    }
    sort(a.begin(), a.end());
    long long add = 0, del = 0;
    int l = 1, r = 0;
    for (auto t : a)
    {
        cout << t.id << ' ';
        add += max(0, l - t.l) + max(0, t.r - r);
        del += max(0, t.l - l) + max(0, r - t.r);
        l = t.l;
        r = t.r;
    }
    cout << "\n"
         << add * u + del * v << "\n";
}
