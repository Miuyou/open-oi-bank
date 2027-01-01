#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int f[N], sz[N], cnt[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        f[i] = i;
        sz[i] = 1;
    }
    int mx = 1;
    cnt[1] = n;
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        x = find(x);
        y = find(y);
        if (x != y)
        {
            if (sz[x] < sz[y])
                swap(x, y);
            cnt[sz[x]]--;
            cnt[sz[y]]--;
            f[y] = x;
            sz[x] += sz[y];
            cnt[sz[x]]++;
            mx = max(mx, sz[x]);
        }
        printf("%d %d\n", mx, cnt[mx]);
    }
}
