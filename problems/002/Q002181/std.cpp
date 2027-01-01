#include <bits/stdc++.h>
using namespace std;
using ld = long double;
struct Event
{
    int x, r;
    bool operator<(const Event &b) const
    {
        return x < b.x;
    }
};
vector<Event> e;
void add(int l, int r, int v)
{
    if (l == r)
        return;
    e.push_back({l, v});
    e.push_back({r, -v});
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int a, b, r;
        scanf("%d%d%d", &a, &b, &r);
        if (a < b)
            add(a, b, r);
        else
        {
            add(a, m, r);
            add(0, b, r);
        }
    }
    e.push_back({0, 0});
    e.push_back({m, 0});
    sort(e.begin(), e.end());
    multiset<int> s = {0};
    int first = 0, last = 0, k = e.size();
    ld area = 0, arc = 0;
    long long side = 0;
    for (int i = 0; i < k;)
    {
        int j = i, x = e[i].x;
        while (j < k && e[j].x == x)
        {
            int r = e[j++].r;
            if (r > 0)
                s.insert(r);
            if (r < 0)
                s.erase(s.find(-r));
        }
        if (x == m)
            break;
        int y = *s.rbegin(), w = e[j].x - x;
        if (!x)
            first = y;
        else
            side += abs(y - last);
        area += (ld)y * y * w;
        arc += (ld)y * w;
        last = y;
        i = j;
    }
    side += abs(first - last);
    ld pi = acosl(-1.L);
    printf("%.12Lf %.12Lf\n", area * pi / m, arc * 2 * pi / m + side);
}
