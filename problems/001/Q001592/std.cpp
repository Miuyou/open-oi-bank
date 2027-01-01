#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int a[N], b[N], cnt[N];
int main()
{
    int n, m, need = 0, l = 1, ans = N, pos = 0;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d", &b[i]);
        if (b[i])
            need++;
    }
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        int x = a[i];
        if (++cnt[x] == b[x])
            need--;
        while (!need)
        {
            if (i - l + 1 < ans)
            {
                ans = i - l + 1;
                pos = l;
            }
            int y = a[l++];
            if (cnt[y]-- == b[y])
                need++;
        }
    }
    if (!pos)
        cout << -1;
    else
        cout << ans << " " << pos << " " << pos + ans - 1;
}
