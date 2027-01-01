#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
struct query
{
    int l, k, id;
};
vector<query> ask[N];
int n, a[N], last[N], c[N], ans[N];
void add(int x, int w)
{
    for (; x <= n; x += x & -x)
        c[x] += w;
}
int kth(int k)
{
    int p = 0;
    for (int d = 1 << __lg(n); d; d >>= 1)
    {
        if (p + d <= n && c[p + d] < k)
        {
            k -= c[p + d];
            p += d;
        }
    }
    return p + 1;
}
int main()
{
    int q, s = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= q; ++i)
    {
        int l, r, k;
        scanf("%d%d%d", &l, &r, &k);
        ask[r].push_back({l, k, i});
    }
    for (int r = 1; r <= n; ++r)
    {
        int &p = last[a[r]];
        if (p)
            add(p, -1);
        else
            s++;
        p = r;
        add(r, 1);
        for (auto [l, k, i] : ask[r])
        {
            if (s < k)
                continue;
            int x = kth(s - k + 1);
            if (x >= l)
                ans[i] = x;
        }
    }
    for (int i = 1; i <= q; ++i)
        printf("%d %d\n", a[ans[i]], ans[i]);
}
