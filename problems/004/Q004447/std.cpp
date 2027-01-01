#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
};
void read(point &a)
{
    scanf("%lld%lld", &a.x, &a.y);
}
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
map<pair<long long, long long>, point> pos;
int main()
{
    int n, ans = 0;
    long long d;
    cin >> n >> d;
    long long w = d / 2 + 1;
    for (int i = 1; i <= n; ++i)
    {
        point p;
        read(p);
        if (ans)
            continue;
        long long x = (p.x + 1000000000) / w, y = (p.y + 1000000000) / w;
        for (int j = -2; j <= 2; ++j)
            for (int k = -2; k <= 2; ++k)
            {
                auto it = pos.find({x + j, y + k});
                if (it != pos.end() && dis(p, it->second) <= d * d)
                    ans = i;
            }
        if (!ans)
            pos[{x, y}] = p;
    }
    cout << ans << '\n';
}
