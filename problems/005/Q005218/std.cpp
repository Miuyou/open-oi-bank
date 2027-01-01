#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    int mn, mx, ans;
};
int a[N];
node f[18][N];
node merge(node x, node y)
{
    return {min(x.mn, y.mn), max(x.mx, y.mx), max({x.ans, y.ans, y.mx - x.mn})};
}
int main()
{
    int n, q, z = 0;
    cin >> n >> q;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int j = 0; (1 << j) < n; ++j)
    {
        int k = 1 << j;
        for (int mid = k; mid < n; mid += k * 2)
        {
            f[j][mid - 1] = {a[mid - 1], a[mid - 1], 0};
            f[j][mid] = {a[mid], a[mid], 0};
            for (int i = mid - 2; i >= mid - k; --i)
                f[j][i] = merge({a[i], a[i], 0}, f[j][i + 1]);
            for (int i = mid + 1; i < min(n, mid + k); ++i)
                f[j][i] = merge(f[j][i - 1], {a[i], a[i], 0});
        }
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        l = (l + z) % n;
        r = (r + z) % n;
        if (l > r)
            swap(l, r);
        if (l == r)
            z = 0;
        else
        {
            int j = 31 - __builtin_clz(l ^ r);
            z = merge(f[j][l], f[j][r]).ans;
        }
        printf("%d\n", z);
    }
}
