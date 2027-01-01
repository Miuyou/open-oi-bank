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
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
point p[200005];
int st[200005], f[200005][19], cnt[200005], top;
bool drop(int u, int v)
{
    return f[u][0] && cross(p[f[u][0]], p[u], p[v]) >= 0;
}
int main()
{
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        char op;
        scanf(" %c", &op);
        if (op == 'U')
            --top;
        else
        {
            read(p[i]);
            int u = st[top];
            if (drop(u, i))
            {
                for (int k = 18; k >= 0; --k)
                    if (drop(f[u][k], i))
                        u = f[u][k];
                u = f[u][0];
            }
            f[i][0] = u;
            for (int k = 1; k <= 18; ++k)
                f[i][k] = f[f[i][k - 1]][k - 1];
            cnt[i] = cnt[u] + 1;
            st[++top] = i;
        }
        printf("%d\n", cnt[st[top]]);
    }
}
