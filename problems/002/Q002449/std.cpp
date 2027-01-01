#include <bits/stdc++.h>
using namespace std;
struct Change
{
    int t, before, after;
};
vector<Change> a[200005];
int val[200005];

int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
        cin >> val[i];
    for (int t = 1; t <= n; ++t)
    {
        int i, x;
        cin >> i >> x;
        if (x != val[i])
        {
            a[i].push_back({t, val[i], x});
            val[i] = x;
        }
    }
    while (q--)
    {
        int p, i, k;
        cin >> p >> i >> k;
        int l = 0, r = a[i].size();
        while (l < r)
        {
            int mid = (l + r) / 2;
            if (a[i][mid].t <= p)
                l = mid + 1;
            else
                r = mid;
        }
        int j = l + k - 1;
        if (j >= (int)a[i].size())
            cout << "NONE\n";
        else
        {
            Change v = a[i][j];
            cout << v.t << ' ' << v.before << ' ' << v.after << '\n';
        }
    }
}
