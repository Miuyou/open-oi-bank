#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], last[N], t[N], s[N], m[N], tree[N * 2];
int query(int l, int r, int n)
{
    int ans = 0;
    for (l += n, r += n; l < r; l >>= 1, r >>= 1)
    {
        if (l & 1)
            ans = max(ans, tree[l++]);
        if (r & 1)
            ans = max(ans, tree[--r]);
    }
    return ans;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n - 2; ++i)
    {
        cin >> a[i];
        last[a[i]] = i;
    }
    priority_queue<int, vector<int>, greater<int>> h;
    for (int i = 1; i <= n; ++i)
    {
        s[i] = n + 1;
        t[i] = n - 1;
        if (!last[i])
            h.push(i);
    }
    for (int i = 1; i <= n - 2; ++i)
    {
        int x = h.top();
        h.pop();
        tree[n + i] = x;
        t[x] = i;
        s[x] = h.top();
        if (last[a[i]] == i)
            h.push(a[i]);
    }
    for (int i = n - 1; i; --i)
        tree[i] = max(tree[i * 2], tree[i * 2 + 1]);
    for (int i = 1; i <= n; ++i)
        m[i] = query(last[i] + 1, t[i], n);
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        if (x > y)
            swap(x, y);
        cout << (m[y] < x && s[x] > y) << "\n";
    }
}
