#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
set<int> s[N];
int a[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s[a[i]].insert(i);
    }
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int i, c;
            cin >> i >> c;
            s[a[i]].erase(i);
            a[i] = c;
            s[c].insert(i);
            continue;
        }
        int l, r, x, c;
        cin >> l >> r >> x >> c;
        auto it = s[c].upper_bound(x), j = it;
        vector<int> v;
        for (int i = 1; i <= 2 && j != s[c].end(); ++i, ++j)
        {
            if (*j > r)
                break;
            v.push_back(*j);
        }
        for (int i = 1; i <= 2 && it != s[c].begin(); ++i)
        {
            --it;
            if (*it < l)
                break;
            v.push_back(*it);
        }
        if (v.size() < 2)
        {
            cout << "-1 0 0\n";
            continue;
        }
        sort(v.begin(), v.end());
        tuple<int, int, int> ans = {INT_MAX, 0, 0};
        for (int u : v)
        {
            for (int w : v)
            {
                if (u >= w)
                    continue;
                int d = 2 * (max(x, w) - min(x, u));
                ans = min(ans, make_tuple(d, u, w));
            }
        }
        auto [d, u, w] = ans;
        cout << d << " " << u << " " << w << "\n";
    }
}
