#include <bits/stdc++.h>
using namespace std;
struct node
{
    vector<int> a;
    int cnt;
    void calc()
    {
        cnt = 0;
        for (int i = 1; i < (int)a.size(); ++i)
            cnt += a[i] != a[i - 1];
    }
};
list<node> v;
int b;
void fix(list<node>::iterator it)
{
    auto jt = next(it);
    auto &a = it->a;
    int n = a.size();
    if (!n)
    {
        v.erase(it);
        return;
    }
    if (n > 2 * b)
    {
        auto k = v.insert(jt, node());
        k->a.assign(a.begin() + b, a.end());
        a.resize(b);
        k->calc();
    }
    else if (jt != v.end() && n + (int)jt->a.size() <= 2 * b)
    {
        for (int x : jt->a)
            a.push_back(x);
        v.erase(jt);
    }
    it->calc();
}
int main()
{
    int n, q;
    cin >> n >> q;
    b = sqrt(n + q);
    for (int i = 0; i < n; ++i)
    {
        if (i % b == 0)
            v.emplace_back();
        int x;
        cin >> x;
        v.back().a.push_back(x);
    }
    for (auto &p : v)
        p.calc();
    while (q--)
    {
        int t, l, r;
        cin >> t >> l;
        if (t == 1 || t == 2)
        {
            int p = t == 1 ? l : l - 1;
            auto it = v.begin();
            while (next(it) != v.end() && p >= (int)it->a.size())
            {
                p -= it->a.size();
                ++it;
            }
            if (t == 1)
            {
                cin >> r;
                it->a.insert(it->a.begin() + p, r);
            }
            else
                it->a.erase(it->a.begin() + p);
            if (it != v.begin())
            {
                auto jt = prev(it);
                fix(it);
                fix(jt);
            }
            else
                fix(it);
        }
        else
        {
            cin >> r;
            int pre = 0, ans = 0;
            for (auto &p : v)
            {
                int m = p.a.size();
                if (l <= 1 && r >= m)
                {
                    ans += p.cnt + (pre != p.a[0]);
                    pre = p.a.back();
                }
                else
                {
                    for (int i = max(1, l); i <= min(r, m); ++i)
                    {
                        ans += pre != p.a[i - 1];
                        pre = p.a[i - 1];
                    }
                }
                l -= m;
                r -= m;
                if (r <= 0)
                    break;
            }
            cout << ans << '\n';
        }
    }
}
