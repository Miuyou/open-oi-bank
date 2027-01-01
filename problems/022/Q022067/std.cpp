#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int f[N], sz[N], cnt[N], mask[N], bad, ans;
vector<pair<int, int>> history;
int find(int x)
{
    while (x != f[x])
        x = f[x];
    return x;
}
void add(int x, int d)
{
    if (mask[x] == 3)
        bad += d;
    else if (mask[x])
        ans += d * cnt[x];
}
void merge(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
    {
        history.push_back({0, 0});
        return;
    }
    if (sz[x] > sz[y])
        swap(x, y);
    history.push_back({x, mask[y]});
    add(x, -1);
    add(y, -1);
    f[x] = y;
    sz[y] += sz[x];
    cnt[y] += cnt[x];
    mask[y] |= mask[x];
    add(y, 1);
}
void undo()
{
    auto [x, m] = history.back();
    history.pop_back();
    if (!x)
        return;
    int y = f[x];
    add(y, -1);
    f[x] = x;
    sz[y] -= sz[x];
    cnt[y] -= cnt[x];
    mask[y] = m;
    add(x, 1);
    add(y, 1);
}
int main()
{
    int n, q;
    string a;
    cin >> n >> q >> a;
    for (int i = 1; i <= n; ++i)
    {
        f[i] = i;
        sz[i] = 1;
        if (a[i - 1] == '?')
            cnt[i] = 1;
        else
            mask[i] = 1 << (a[i - 1] - '0');
    }
    while (q--)
    {
        int op, x, y;
        cin >> op;
        if (op == 1)
        {
            cin >> x >> y;
            merge(x, y);
        }
        else
            undo();
        cout << (bad ? -1 : ans) << "\n";
    }
}
