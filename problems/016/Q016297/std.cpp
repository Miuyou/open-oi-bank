#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int v[N];
struct item
{
    int x, y, id, t, d;
    bool operator<(const item &b) const
    {
        if (x != b.x)
            return x < b.x;
        if (y != b.y)
            return y < b.y;
        return id > b.id;
    }
};
priority_queue<item> a[2];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int j = 1; j <= q; ++j)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int i, s, d;
            cin >> i >> s >> d;
            v[i] = j;
            a[0].push({s, -d, i, j, d});
            a[1].push({-d, s, i, j, d});
        }
        else if (op == 2)
        {
            int i;
            cin >> i;
            v[i] = 0;
        }
        else
        {
            auto &h = a[op - 3];
            int ans = 0;
            while (!h.empty())
            {
                auto u = h.top();
                h.pop();
                if (v[u.id] != u.t || u.d < j)
                    continue;
                ans = u.id;
                v[ans] = 0;
                break;
            }
            cout << ans << "\n";
        }
    }
}
