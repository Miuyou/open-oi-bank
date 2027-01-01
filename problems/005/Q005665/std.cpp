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

vector<int> v[N];
void read()
{
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
}

int p[N], a[N], b[N];
bool on[N];
int main()
{
    cin >> n >> m;
    read();
    init();
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    int cnt = 0, best = 0;
    for (int i = n; i; --i)
    {
        a[i] = cnt;
        b[i] = best;
        int x = p[i];
        on[x] = 1;
        cnt++;
        for (int y : v[x])
            if (on[y] && merge(x, y))
                --cnt;
        best = max(best, s[find(x)]);
    }
    for (int i = 1; i <= n; ++i)
        printf("%d %d\n", a[i], b[i]);
}
