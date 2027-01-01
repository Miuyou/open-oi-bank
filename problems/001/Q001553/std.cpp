#include <bits/stdc++.h>
using namespace std;
map<string, vector<int>> pos;
int main()
{
    int n, q;
    cin >> n >> q;
    string s;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s;
        pos[s].push_back(i);
    }
    while (q--)
    {
        int l, r, k;
        cin >> l >> r >> k >> s;
        auto it = pos.find(s);
        if (it == pos.end())
        {
            puts("-1");
            continue;
        }
        auto &v = it->second;
        int p = lower_bound(v.begin(), v.end(), l) - v.begin();
        p += k - 1;
        if (p < (int)v.size() && v[p] <= r)
            printf("%d\n", v[p]);
        else
            puts("-1");
    }
}
