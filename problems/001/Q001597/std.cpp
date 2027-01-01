#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N], lo[N], hi[N], s[N], t[N];
int main()
{
    int n, m, need = 0;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d", &lo[i], &hi[i]);
        if (lo[i])
            ++need;
    }
    int p = 1, q = 1;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        a[i] = x;
        s[x]++;
        while (s[x] > hi[x])
            s[a[p++]]--;
        if (++t[x] == lo[x])
            --need;
        while (!need && q <= i)
        {
            int y = a[q++];
            if (t[y]-- == lo[y])
                ++need;
        }
        ans += max(0, q - p);
    }
    cout << ans;
}
