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
long long sq(long long x)
{
    return x * x;
}
point a[50005];
map<pair<long long, long long>, point> pos;
long long w = 1LL << 31, best = LLONG_MAX;
long long cell(long long x)
{
    return (x + 1000000000) / w;
}
void insertpt(point p)
{
    pos[{cell(p.x), cell(p.y)}] = p;
}
void add(int i)
{
    if (!best)
        return;
    if (i == 2)
        best = dis(a[1], a[2]);
    else
    {
        long long x = cell(a[i].x), y = cell(a[i].y);
        for (int j = -3; j <= 3; ++j)
            for (int k = -3; k <= 3; ++k)
            {
                auto it = pos.find({x + j, y + k});
                if (it != pos.end())
                    best = min(best, dis(a[i], it->second));
            }
    }
    if (!best)
        return;
    long long old = w;
    while (2 * sq(w - 1) >= best)
        w /= 2;
    if (i == 2 || old != w)
    {
        pos.clear();
        for (int j = 1; j <= i; ++j)
            insertpt(a[j]);
    }
    else
        insertpt(a[i]);
}
int main()
{
    int n;
    cin >> n;
    read(a[1]);
    printf("-1");
    for (int i = 2; i <= n; ++i)
    {
        read(a[i]);
        add(i);
        printf(" %lld", best);
    }
    putchar('\n');
}
