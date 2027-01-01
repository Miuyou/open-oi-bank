#include <bits/stdc++.h>
using namespace std;
using LL = long long;
const int N = 300005;
struct Query
{
    int l, id;
    LL x;
};
vector<Query> ask[N];
LL b[60], a[N], ans[N];
int pos[60];
void add(LL x, int p)
{
    for (int i = 59; i >= 0; --i)
    {
        if (!(x >> i & 1))
            continue;
        if (p > pos[i])
        {
            swap(b[i], x);
            swap(pos[i], p);
        }
        if (!p)
            return;
        x ^= b[i];
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    for (int i = 1; i <= q; ++i)
    {
        int l, r;
        LL x;
        scanf("%d%d%lld", &l, &r, &x);
        ask[r].push_back({l, i, x});
    }
    for (int i = 1; i <= n; ++i)
    {
        add(a[i], i);
        for (auto [l, id, x] : ask[i])
        {
            for (int j = 59; j >= 0; --j)
                if (pos[j] >= l)
                    x = max(x, x ^ b[j]);
            ans[id] = x;
        }
    }
    for (int i = 1; i <= q; ++i)
        printf("%lld\n", ans[i]);
}
