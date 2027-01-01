#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int d[N], c[N], ans[N], m;
vector<pair<int, int>> ask[N];
void add(int x)
{
    for (int i = x; i <= m; i += i & -i)
        ++c[i];
}
int sum(int x)
{
    int s = 0;
    for (int i = x; i > 0; i -= i & -i)
        s += c[i];
    return s;
}
int main()
{
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        int l, r;
        cin >> l >> r;
        ask[r / 2].push_back({l, i});
        m = max(m, r);
    }
    for (int i = 1; i <= m / 2; ++i)
    {
        for (int j = i * 2; j <= m / 2; j += i)
            d[j] = i;
    }
    int cnt = 0;
    for (int y = 0; y <= m / 2; ++y)
    {
        if (d[y])
        {
            add(d[y]);
            ++cnt;
        }
        for (auto [l, i] : ask[y])
            ans[i] = cnt - sum(l - 1);
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
