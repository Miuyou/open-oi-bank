#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, tag[4 * N], op[N], l[N], r[N], w[N], last[N];
long long a[N], b[N], ans[N];
vector<int> ask[N];
void cover(int p, int x, int y, int i)
{
    if (l[i] <= x && y <= r[i])
    {
        tag[p] = i;
        return;
    }
    int mid = (x + y) / 2;
    if (l[i] <= mid)
        cover(p * 2, x, mid, i);
    if (r[i] > mid)
        cover(p * 2 + 1, mid + 1, y, i);
}
int find(int p, int x, int y, int pos)
{
    if (x == y)
        return tag[p];
    int mid = (x + y) / 2;
    if (pos <= mid)
        return max(tag[p], find(p * 2, x, mid, pos));
    return max(tag[p], find(p * 2 + 1, mid + 1, y, pos));
}
void add(int x, long long v, int t)
{
    for (; x <= n; x += x & -x)
    {
        a[x] += v;
        b[x] += t * v;
    }
}
long long get(int i)
{
    long long z = 0;
    for (int x = l[i]; x; x -= x & -x)
        z += b[x] - last[i] * a[x];
    return z;
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
    {
        cin >> op[i] >> l[i];
        if (op[i] == 1)
            cin >> r[i] >> w[i];
        if (op[i] == 2)
        {
            cin >> r[i];
            cover(1, 1, n, i);
        }
        if (op[i] == 3)
        {
            last[i] = find(1, 1, n, l[i]);
            ask[last[i]].push_back(i);
        }
    }
    for (int i = 1; i <= q; ++i)
    {
        if (op[i] == 1)
        {
            add(l[i], w[i], i);
            add(r[i] + 1, -w[i], i);
        }
        for (int j : ask[i])
            ans[j] = -get(j);
        if (op[i] == 3)
            cout << ans[i] + get(i) << "\n";
    }
}
