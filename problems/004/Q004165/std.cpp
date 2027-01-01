#include <bits/stdc++.h>
using namespace std;
const int N = 100 + 10;
const int M = 400 + 10;
const long long INF = 1LL << 60;
struct Road
{
    int x, y, c, w, f;
};
Road a[M];
long long d[N];
long long path(int n, int m, int k)
{
    fill(d + 1, d + n + 1, INF);
    d[a[k].x] = 0;
    for (int j = 1; j < n; ++j)
    {
        bool change = false;
        for (int i = 1; i <= m; ++i)
        {
            if (i == k)
                continue;
            Road b = a[i];
            if (b.f < b.c && d[b.x] != INF && d[b.y] > d[b.x] + b.w)
            {
                d[b.y] = d[b.x] + b.w;
                change = true;
            }
            if (b.f && d[b.y] != INF && d[b.x] > d[b.y] - b.w)
            {
                d[b.x] = d[b.y] - b.w;
                change = true;
            }
        }
        if (!change)
            break;
    }
    return d[a[k].y];
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        Road &b = a[i];
        cin >> b.x >> b.y >> b.c >> b.w >> b.f;
    }
    for (int i = 1; i <= m; ++i)
    {
        long long z = a[i].f ? path(n, m, i) : INF;
        if (z == INF)
            cout << "INF\n";
        else
            cout << z - a[i].w << "\n";
    }
}
