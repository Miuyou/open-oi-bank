#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

int f[N], s[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
void init()
{
    for (int i = 1; i <= n; ++i)
    {
        f[i] = i;
        s[i] = 1;
    }
}
bool merge(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return 0;
    if (s[x] < s[y])
        swap(x, y);
    f[y] = x;
    s[x] += s[y];
    return 1;
}

int p[N], w[N];
int main()
{
    cin >> n >> m;
    init();
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        merge(x, y);
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        if (find(i) == find(p[i]))
            ans += w[p[i]];
    cout << ans;
}
