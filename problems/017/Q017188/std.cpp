#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 1000000007;
const long long inf = 1LL << 60;
int to[N], x[N], y[N];
bool vis[N];
struct Node
{
    long long w = inf;
    int c = 0;
} f[N], g[N];
void add(Node &a, long long w, int c)
{
    if (w < a.w)
        a = {w, c};
    else if (w == a.w)
        a.c = (a.c + c) % mod;
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        cin >> to[a] >> x[a] >> y[a];
    }
    f[0] = {0, 1};
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
            continue;
        int d = 0;
        long long p = 0, q = 0;
        for (int j = i; !vis[j]; j = to[j])
        {
            vis[j] = true;
            ++d;
            p += x[j];
            q += y[j];
        }
        fill(g, g + k + 1, Node{});
        for (int j = 0; j <= k; ++j)
        {
            if (f[j].w == inf)
                continue;
            add(g[j], f[j].w + p, f[j].c);
            if (j + d <= k)
                add(g[j + d], f[j].w + q, f[j].c);
        }
        copy(g, g + k + 1, f);
    }
    if (f[k].w == inf)
        cout << "-1 0";
    else
        cout << f[k].w << " " << f[k].c;
}
