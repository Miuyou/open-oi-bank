#include <bits/stdc++.h>
using namespace std;
struct Order
{
    int id, len;
};
int main()
{
    int q;
    cin >> q;
    multimap<int, Order> a;
    for (int i = 1; i <= q; ++i)
    {
        char op;
        int c, x;
        cin >> op >> c >> x;
        if (op == 'A')
        {
            a.insert({c, {i, x}});
            continue;
        }
        auto [it, last] = a.equal_range(c);
        vector<int> ans;
        while (it != last)
        {
            if (it->second.len <= x)
            {
                x -= it->second.len;
                ans.push_back(it->second.id);
                it = a.erase(it);
            }
            else
                ++it;
        }
        cout << ans.size();
        for (int id : ans)
            cout << " " << id;
        cout << "\n";
    }
    cout << a.size();
    for (auto &p : a)
        cout << " " << p.second.id;
    cout << "\n";
}
