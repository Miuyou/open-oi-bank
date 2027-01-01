#include <bits/stdc++.h>
using namespace std;
const int M = 300000 + 10;
struct edge
{
    int w, t, id;
    bool operator<(const edge &b) const
    {
        if (w != b.w)
            return w < b.w;
        return id < b.id;
    }
};
edge e[M];
int x[M], y[M];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d", &e[i].w, &e[i].t);
        e[i].id = i;
    }
    sort(e + 1, e + m + 1);
    int k = 1, a = 2, b = 3;
    for (int i = 1; i <= m; ++i)
    {
        int id = e[i].id;
        if (e[i].t)
        {
            x[id] = 1;
            y[id] = ++k;
        }
        else
        {
            if (b > k)
            {
                puts("-1");
                return 0;
            }
            x[id] = a;
            y[id] = b;
            if (++a == b)
            {
                a = 2;
                b++;
            }
        }
    }
    if (k != n)
    {
        puts("-1");
        return 0;
    }
    for (int i = 1; i <= m; ++i)
        printf("%d %d\n", x[i], y[i]);
}
