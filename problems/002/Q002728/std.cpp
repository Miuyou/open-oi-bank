#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int fa[N], head[N], tail[N], nxt[N];
bool seen[N];
int main()
{
    int n, s, cnt = 1;
    cin >> n >> s;
    int x = s;
    seen[x] = true;
    for (int i = 2; i < 2 * n; ++i)
    {
        int y;
        scanf("%d", &y);
        if (!seen[y])
        {
            cnt++;
            seen[y] = true;
            fa[y] = x;
            if (tail[x])
                nxt[tail[x]] = y;
            else
                head[x] = y;
            tail[x] = y;
        }
        else if (y != fa[x])
        {
            cout << -1;
            return 0;
        }
        x = y;
    }
    if (cnt < n || x != s)
        cout << -1;
    else
    {
        for (int i = 1; i <= n; ++i)
            printf("%d %d\n", head[i], nxt[i]);
    }
}
