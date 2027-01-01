#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int a[N], pos[N], s[N], l[N], r[N], d;
long long ans, sum;
void dfs(int p, int x, int y)
{
    if (!p)
        return;
    if (p - x <= y - p)
    {
        for (int i = x; i < p; ++i)
        {
            int j = pos[a[p] - a[i]];
            if (j > p && j <= y && j - i >= d)
            {
                ans++;
                sum += j - i + 1;
            }
        }
    }
    else
    {
        for (int j = p + 1; j <= y; ++j)
        {
            int i = pos[a[p] - a[j]];
            if (i >= x && i < p && j - i >= d)
            {
                ans++;
                sum += j - i + 1;
            }
        }
    }
    dfs(l[p], x, p - 1);
    dfs(r[p], p + 1, y);
}
int main()
{
    int n, top = 0;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        pos[a[i]] = i;
        while (top && a[s[top]] < a[i])
            l[i] = s[top--];
        if (top)
            r[s[top]] = i;
        s[++top] = i;
    }
    dfs(s[1], 1, n);
    cout << ans << " " << sum;
}
