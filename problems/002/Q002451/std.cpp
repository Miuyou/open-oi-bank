#include <bits/stdc++.h>
using namespace std;
vector<int> pos[50005], heavy;
bool active[50005];

int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        pos[x].push_back(i);
    }
    int b = sqrt(n);
    for (int i = 1; i <= m; ++i)
        if ((int)pos[i].size() > b)
            heavy.push_back(i);
    set<int> hit;
    while (q--)
    {
        char c;
        int x;
        cin >> c >> x;
        if (c == 'B')
        {
            active[x] = !active[x];
            if ((int)pos[x].size() <= b)
            {
                for (int p : pos[x])
                {
                    if (active[x])
                        hit.insert(p);
                    else
                        hit.erase(p);
                }
            }
        }
        else
        {
            auto it = hit.upper_bound(x);
            int ans = it == hit.end() ? n + 1 : *it;
            for (int i : heavy)
                if (active[i])
                {
                    auto &v = pos[i];
                    auto j = upper_bound(v.begin(), v.end(), x);
                    if (j != v.end())
                        ans = min(ans, *j);
                }
            cout << (ans == n + 1 ? 0 : ans) << '\n';
        }
    }
}
