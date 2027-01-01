#include <bits/stdc++.h>
using namespace std;
struct block
{
    vector<int> a, b;
    bool rev = 0;
    block(vector<int> v) : a(v), b(v)
    {
        sort(b.begin(), b.end());
    }
    void push()
    {
        if (rev)
            reverse(a.begin(), a.end());
        rev = 0;
    }
};
list<block> s;
int B;
void build(vector<int> &a)
{
    s.clear();
    int n = a.size();
    for (int i = 0; i < n; i += B)
    {
        s.emplace_back(vector<int>(a.begin() + i, a.begin() + min(n, i + B)));
    }
}
list<block>::iterator cut(int p)
{
    for (auto it = s.begin(); it != s.end(); ++it)
    {
        if (!p)
            return it;
        int n = it->a.size();
        if (p >= n)
        {
            p -= n;
            continue;
        }
        it->push();
        vector<int> a = it->a;
        *it = block(vector<int>(a.begin(), a.begin() + p));
        return s.emplace(next(it), vector<int>(a.begin() + p, a.end()));
    }
    return s.end();
}
int main()
{
    int n, q;
    cin >> n >> q;
    B = sqrt(n);
    vector<int> a(n);
    for (int &x : a)
        scanf("%d", &x);
    build(a);
    for (int i = 1; i <= q; ++i)
    {
        int op, l, r;
        scanf("%d%d%d", &op, &l, &r);
        auto u = cut(l - 1);
        auto v = cut(r);
        if (op == 1)
        {
            list<block> t;
            while (u != v)
            {
                auto it = u++;
                it->rev = !it->rev;
                t.splice(t.begin(), s, it);
            }
            s.splice(v, t);
        }
        else
        {
            int h, ans = 0;
            scanf("%d", &h);
            for (auto it = u; it != v; ++it)
            {
                ans += upper_bound(it->b.begin(), it->b.end(), h) - it->b.begin();
            }
            printf("%d\n", ans);
        }
        if (i % B == 0)
        {
            a.clear();
            for (auto &t : s)
            {
                t.push();
                a.insert(a.end(), t.a.begin(), t.a.end());
            }
            build(a);
        }
    }
}
