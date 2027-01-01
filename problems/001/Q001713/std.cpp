#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int p[N];
int len(int x)
{
    int s = 0;
    while (x)
    {
        s++;
        x = p[x];
    }
    return s;
}
int main()
{
    int n, u, v;
    cin >> n >> u >> v;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &p[i]);
    int a = len(u), b = len(v), x = 0, y = 0;
    while (a - x > b - y)
    {
        u = p[u];
        x++;
    }
    while (b - y > a - x)
    {
        v = p[v];
        y++;
    }
    while (u != v)
    {
        u = p[u];
        v = p[v];
        x++;
        y++;
    }
    if (!u)
        cout << 0;
    else
        cout << u << " " << x << " " << y;
}
