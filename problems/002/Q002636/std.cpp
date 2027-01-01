#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int f[N], sz[N], d[N], cnt[N];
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
    cnt[0] = n;
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        x = find(x);
        y = find(y);
        if (sz[x] < sz[y])
            swap(x, y);
        cnt[d[x]]--;
        if (x == y)
            d[x]++;
        else
        {
            cnt[d[y]]--;
            f[y] = x;
            sz[x] += sz[y];
            d[x] += d[y];
        }
        cnt[d[x]]++;
        printf("%d %d\n", cnt[0], cnt[1]);
    }
}
