#include <bits/stdc++.h>
using namespace std;
map<int, int> a;
long long ans;

void del(map<int, int>::iterator p)
{
    ans -= 1LL * (p->first - prev(p)->first) * (p->second - next(p)->second);
    a.erase(p);
}

int main()
{
    int n;
    cin >> n;
    a[0] = 1000000001;
    a[1000000001] = 0;
    while (n--)
    {
        int x, y;
        cin >> x >> y;
        auto p = a.lower_bound(x);
        if (p->second < y)
        {
            if (p->first == x)
            {
                auto t = p;
                ++p;
                del(t);
            }
            while (prev(p)->second <= y)
                del(prev(p));
            ans += 1LL * (x - prev(p)->first) * (y - p->second);
            a.emplace_hint(p, x, y);
        }
        cout << ans << '\n';
    }
}
