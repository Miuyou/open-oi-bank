#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N];
map<int, vector<int>> pos;
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        p[i] = p[i - 1] ^ x;
        pos[p[i]].push_back(i);
    }
    while (q--)
    {
        int l, r, u, v;
        cin >> l >> r >> u >> v;
        int w = p[l - 1] ^ u;
        auto it = pos.find(w);
        if (w != (p[r] ^ v) || it == pos.end())
        {
            cout << "0 0\n";
            continue;
        }
        auto &a = it->second;
        auto x = lower_bound(a.begin(), a.end(), l);
        auto y = lower_bound(x, a.end(), r);
        if (x == y)
        {
            cout << "0 0\n";
            continue;
        }
        int mid = l + r - 1;
        auto i = lower_bound(x, y, (mid + 1) / 2);
        if (i == y || (i != x && mid - 2 * (*prev(i)) <= 2 * (*i) - mid))
            --i;
        cout << y - x << " " << *i << "\n";
    }
}
