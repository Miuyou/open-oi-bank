#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long x[N], w[N];
int tree[N * 4];
vector<long long> pos;
long long val(int i, int t)
{
    return x[i] * x[i] + w[i] - 2 * x[i] * pos[t];
}
bool better(int i, int j, int t)
{
    if (!i || !j)
        return i > j;
    long long a = val(i, t), b = val(j, t);
    return a != b ? a < b : i < j;
}
void insert(int p, int l, int r, int i)
{
    if (!tree[p])
    {
        tree[p] = i;
        return;
    }
    int mid = (l + r) / 2;
    if (better(i, tree[p], mid))
        swap(i, tree[p]);
    if (l == r)
        return;
    if (better(i, tree[p], l))
        insert(p * 2, l, mid, i);
    else if (better(i, tree[p], r))
        insert(p * 2 + 1, mid + 1, r, i);
}
int query(int p, int l, int r, int t)
{
    if (!tree[p] || l == r)
        return tree[p];
    int mid = (l + r) / 2;
    int v = t <= mid ? query(p * 2, l, mid, t) : query(p * 2 + 1, mid + 1, r, t);
    return better(v, tree[p], t) ? v : tree[p];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld%lld", &x[i], &w[i]);
        pos.push_back(x[i]);
    }
    sort(pos.begin(), pos.end());
    pos.erase(unique(pos.begin(), pos.end()), pos.end());
    int m = pos.size();
    for (int i = 1; i <= n; ++i)
    {
        int p = lower_bound(pos.begin(), pos.end(), x[i]) - pos.begin();
        if (i > 1)
        {
            int j = query(1, 0, m - 1, p);
            long long d = x[i] - x[j];
            printf("%d %lld\n", j, d * d + w[j]);
        }
        insert(1, 0, m - 1, i);
    }
}
