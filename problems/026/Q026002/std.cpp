#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int ans[N];
set<pair<int, int>> s;

int main()
{
    int m, q, cnt = 0;
    cin >> m >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op, p;
        cin >> op >> p;
        if (op == 1)
        {
            ++cnt;
            ans[cnt] = p == m + 1 ? -1 : 0;
            s.insert({p, cnt});
        }
        else
        {
            auto it = s.lower_bound({p, 0});
            while (it != s.end())
            {
                ans[it->second] = i;
                it = s.erase(it);
            }
            if (op == 2)
                ++m;
            else
                --m;
        }
    }
    for (int i = 1; i <= cnt; ++i)
        cout << ans[i] << (i == cnt ? '\n' : ' ');
}
