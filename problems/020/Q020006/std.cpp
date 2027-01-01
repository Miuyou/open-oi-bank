#include <bits/stdc++.h>
using namespace std;
list<int> a[200010];
set<pair<int, int>> s;
void del(int x)
{
    if (!a[x].empty())
        s.erase({a[x].front(), x});
}
void add(int x)
{
    if (!a[x].empty())
        s.insert({a[x].front(), x});
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        char c;
        cin >> c;
        if (c == 'A')
        {
            int x;
            cin >> x;
            del(x);
            a[x].push_back(i);
            add(x);
        }
        else if (c == 'J')
        {
            int x, y;
            cin >> x >> y;
            del(x);
            del(y);
            a[y].splice(a[y].end(), a[x]);
            add(y);
        }
        else if (s.empty())
        {
            cout << "0 0\n";
        }
        else
        {
            auto [id, x] = *s.begin();
            cout << id << " " << x << "\n";
            s.erase(s.begin());
            a[x].pop_front();
            add(x);
        }
    }
}
