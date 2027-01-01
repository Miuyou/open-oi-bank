#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], p[N], f[N], pre[N], ans[N];
int main()
{
    int n, d, m = 0, id = 0;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (i > d)
        {
            int j = i - d, k = f[j];
            if (!p[k] || a[p[k]] > a[j])
                p[k] = j;
            m = max(m, k);
        }
        int l = 0, r = m;
        while (l < r)
        {
            int mid = (l + r + 1) / 2;
            if (a[p[mid]] < a[i])
                l = mid;
            else
                r = mid - 1;
        }
        f[i] = l + 1;
        pre[i] = p[l];
        if (f[i] > f[id])
            id = i;
    }
    int k = 0;
    while (id)
    {
        ans[++k] = id;
        id = pre[id];
    }
    cout << k << "\n";
    for (int i = k; i >= 1; --i)
    {
        cout << ans[i];
        if (i > 1)
            cout << " ";
    }
}
