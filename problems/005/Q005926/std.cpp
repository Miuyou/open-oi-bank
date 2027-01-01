#include <bits/stdc++.h>
using namespace std;
set<int> p;
void add(int x)
{
    for (int i = 2; i * i <= x; ++i)
        if (x % i == 0)
        {
            p.insert(i);
            while (x % i == 0)
                x /= i;
        }
    if (x > 1)
        p.insert(x);
}
int main()
{
    int n, x, y;
    cin >> n >> x >> y;
    add(x);
    add(y);
    for (int i = 2; i <= n; ++i)
    {
        cin >> x >> y;
        for (auto it = p.begin(); it != p.end();)
        {
            if (x % *it && y % *it)
                it = p.erase(it);
            else
                ++it;
        }
    }
    cout << p.size() << " " << (p.empty() ? -1 : *p.begin());
}
