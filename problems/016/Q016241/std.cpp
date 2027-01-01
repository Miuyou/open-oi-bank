#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
vector<int> p[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        p[x].push_back(i);
    }
    while (q--)
    {
        int l, r, x, y, z, d;
        cin >> l >> r >> x >> y >> z >> d;
        auto a = lower_bound(p[x].begin(), p[x].end(), l);
        auto b = upper_bound(p[z].begin(), p[z].end(), r);
        if (a == p[x].end() || b == p[z].begin())
        {
            cout << 0 << "\n";
            continue;
        }
        int u = *a, v = *prev(b);
        if (u + d > v - d)
        {
            cout << 0 << "\n";
            continue;
        }
        auto i = lower_bound(p[y].begin(), p[y].end(), u + d);
        auto j = upper_bound(p[y].begin(), p[y].end(), v - d);
        cout << j - i << "\n";
    }
}
