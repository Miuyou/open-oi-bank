#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, a[N], s[N], last[N], c[N], ans[N];
vector<pair<int, int>> ask[N];
void change(int x, int w)
{
    for (; x <= n; x += x & -x)
        c[x] ^= w;
}
int query(int x)
{
    int res = 0;
    for (; x; x -= x & -x)
        res ^= c[x];
    return res;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        s[i] = s[i - 1] ^ a[i];
    }
    for (int i = 1; i <= q; ++i)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        ask[r].push_back({l, i});
    }
    for (int r = 1; r <= n; ++r)
    {
        int &p = last[a[r]];
        if (p)
            change(p, a[r]);
        p = r;
        change(r, a[r]);
        for (auto [l, i] : ask[r])
            ans[i] = s[r] ^ s[l - 1] ^ query(r) ^ query(l - 1);
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[i]);
}
