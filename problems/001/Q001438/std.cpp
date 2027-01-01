#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct game
{
    int u, v, x, y;
} a[500010];
int s[N], b[N], p[N];
bool better(int x, int y)
{
    if (s[x] != s[y])
        return s[x] > s[y];
    if (b[x] != b[y])
        return b[x] > b[y];
    return x < y;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        p[i] = i;
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        char c;
        scanf("%d%d %c", &u, &v, &c);
        int x = c == 'W' ? 3 : c == 'D';
        int y = c == 'L' ? 3 : c == 'D';
        a[i] = {u, v, x, y};
        s[u] += x;
        s[v] += y;
    }
    for (int i = 1; i <= m; ++i)
    {
        auto [u, v, x, y] = a[i];
        if (s[u] == s[v])
        {
            b[u] += x;
            b[v] += y;
        }
    }
    sort(p + 1, p + n + 1, better);
    for (int i = 1; i <= n; ++i)
        printf("%d%c", p[i], i == n ? '\n' : ' ');
}
