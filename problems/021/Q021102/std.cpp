#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], c[N], m, f[N];
long long g[N];
void change(int x, int y)
{
    swap(a[x], a[y]);
    swap(c[x], c[y]);
}
int down(int x)
{
    while (x * 2 <= m)
    {
        int y = x * 2;
        if (y < m && a[y + 1] > a[y])
            ++y;
        if (a[x] >= a[y])
            break;
        change(x, y);
        x = y;
    }
    return x;
}
void update(int x)
{
    int l = x * 2, r = l + 1;
    int u = l <= m && c[l] == c[x] ? f[l] : 0;
    int v = r <= m && c[r] == c[x] ? f[r] : 0;
    f[x] = 1 + u + v;
    g[x] = u + v + 1LL * u * v;
    if (l <= m)
        g[x] += g[l];
    if (r <= m)
        g[x] += g[r];
}
int main()
{
    cin >> m;
    for (int i = 1; i <= m; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
        cin >> c[i];
    for (int i = m / 2; i >= 1; --i)
        down(i);
    for (int i = m; i >= 1; --i)
        update(i);
    cout << g[1];
    while (m > 1)
    {
        change(1, m);
        int p = m;
        --m;
        int z = down(1);
        for (int i = p / 2; i; i /= 2)
            update(i);
        for (int i = z; i; i /= 2)
            update(i);
        cout << " " << g[1];
    }
    cout << "\n";
}
