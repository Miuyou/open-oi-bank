#include <bits/stdc++.h>
using namespace std;
map<int, queue<int>> s[2];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int t, x;
        cin >> t >> x;
        auto &a = s[t ^ 1];
        if (a.empty())
        {
            s[t][x].push(i);
            cout << 0 << " ";
            continue;
        }
        auto it = a.lower_bound(x);
        if (it == a.end())
            --it;
        else if (it != a.begin())
        {
            auto p = prev(it);
            if (x - p->first < it->first - x ||
                (x - p->first == it->first - x && p->second.front() < it->second.front()))
                it = p;
        }
        cout << it->second.front() << " ";
        it->second.pop();
        if (it->second.empty())
            a.erase(it);
    }
}
