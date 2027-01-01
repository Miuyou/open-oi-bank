#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
string init[N], now[N];
map<string, int> id;
int main()
{
    int q, n = 0;
    cin >> q;
    while (q--)
    {
        int op;
        string s, t;
        cin >> op >> s;
        if (op == 1)
        {
            if (id.count(s))
                continue;
            id[s] = ++n;
            init[n] = now[n] = s;
        }
        else if (op == 2)
        {
            cin >> t;
            auto it = id.find(s);
            if (it == id.end() || id.count(t))
                continue;
            int x = it->second;
            id[t] = x;
            now[x] = t;
            id.erase(it);
        }
        else
        {
            auto it = id.find(s);
            if (it == id.end())
                continue;
            now[it->second].clear();
            id.erase(it);
        }
    }
    cout << id.size() << "\n";
    for (int i = 1; i <= n; ++i)
        if (!now[i].empty())
            cout << init[i] << " " << now[i] << "\n";
}
