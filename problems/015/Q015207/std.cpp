#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, first[N], secondpos[N], third[N];
long long c[N], ans[N];
vector<pair<int, int>> ask[N];
void add(int p, int x)
{
    for (; p <= n; p += p & -p)
        c[p] += x;
}
long long sum(int p)
{
    long long s = 0;
    for (; p; p -= p & -p)
        s += c[p];
    return s;
}
int main()
{
    int q;
    cin >> n >> q;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= q; ++i)
    {
        int l, r;
        cin >> l >> r;
        ask[r].push_back({l, i});
    }
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        if (third[x])
        {
            int d = first[x] - secondpos[x];
            add(1, d);
            add(third[x] + 1, -d);
        }
        third[x] = secondpos[x];
        secondpos[x] = first[x];
        first[x] = i;
        for (auto [l, id] : ask[i])
            ans[id] = sum(l);
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
