#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
int n, x[N], y[N], a[N];
long long w[N], f[N], bit[N];
vector<int> touched;
void update(int p, long long v)
{
    if (!v)
        return;
    for (; p <= n; p += p & -p)
    {
        if (!bit[p])
            touched.push_back(p);
        bit[p] = max(bit[p], v);
    }
}
long long query(int p)
{
    long long ans = 0;
    for (; p; p -= p & -p)
        ans = max(ans, bit[p]);
    return ans;
}
void solve(int l, int r)
{
    if (l == r)
    {
        f[l] = max(f[l], w[l]);
        return;
    }
    int mid = (l + r) / 2;
    solve(l, mid);
    vector<int> left, right;
    for (int i = l; i <= mid; ++i)
        left.push_back(i);
    for (int i = mid + 1; i <= r; ++i)
        right.push_back(i);
    sort(left.begin(), left.end(), [](int u, int v)
         { return x[u] < x[v]; });
    sort(right.begin(), right.end(), [](int u, int v)
         { return x[u] < x[v]; });
    int j = 0;
    for (int i : right)
    {
        while (j < (int)left.size() && x[left[j]] < x[i])
        {
            update(y[left[j]], f[left[j]]);
            ++j;
        }
        f[i] = max(f[i], w[i] + query(y[i] - 1));
    }
    for (int p : touched)
        bit[p] = 0;
    touched.clear();
    solve(mid + 1, r);
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> y[i] >> w[i];
        a[i] = y[i];
    }
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i)
        y[i] = lower_bound(a + 1, a + n + 1, y[i]) - a;
    solve(1, n);
    cout << *max_element(f + 1, f + n + 1) << '\n';
}
