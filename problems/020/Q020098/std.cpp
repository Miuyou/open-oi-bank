#include <bits/stdc++.h>
using namespace std;
struct Basket
{
    int s = 0;
    map<int, int> cnt;
    multiset<int> sizes;
    void change(int c, int d)
    {
        if (d < 0 && !cnt.count(c))
            return;
        int old = cnt[c];
        if (old)
            sizes.erase(sizes.find(old));
        s += d;
        if (old + d)
        {
            cnt[c] = old + d;
            sizes.insert(old + d);
        }
        else
            cnt.erase(c);
    }
    int answer() const
    {
        if (sizes.size() < 3)
            return 0;
        auto it = sizes.rbegin();
        int a = *it;
        ++it;
        int b = *it;
        return min({s / 3, (s - a) / 2, s - a - b});
    }
    void clear()
    {
        cnt.clear();
        sizes.clear();
        s = 0;
    }
};
int main()
{
    int n, q;
    cin >> n >> q;
    vector<Basket> a(n + 1);
    while (q--)
    {
        char op;
        int x;
        cin >> op >> x;
        if (op == 'Q')
            cout << a[x].answer() << "\n";
        else if (op == 'M')
        {
            int y;
            cin >> y;
            if (a[x].s > a[y].s)
                swap(a[x], a[y]);
            for (auto [c, k] : a[x].cnt)
                a[y].change(c, k);
            a[x].clear();
        }
        else
        {
            int c;
            cin >> c;
            a[x].change(c, op == 'A' ? 1 : -1);
        }
    }
}
