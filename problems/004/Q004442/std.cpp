#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
};
struct event
{
    int at, after;
};
bool operator<(point a, point b)
{
    return a.y * b.x < b.y * a.x;
}
map<point, event> e;
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        point a, b;
        int t;
        scanf("%lld%lld%lld%lld%d", &a.x, &a.y, &b.x, &b.y, &t);
        if (b < a)
            swap(a, b);
        if (t && a < b)
        {
            ++e[a].after;
            --e[b].at;
        }
        else
        {
            ++e[a].at;
            --e[b].after;
        }
    }
    int cur = 0, ans = 0;
    for (auto p : e)
    {
        cur += p.second.at;
        ans = max(ans, cur);
        cur += p.second.after;
        ans = max(ans, cur);
    }
    cout << ans << '\n';
}
