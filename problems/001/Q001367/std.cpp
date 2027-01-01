#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int a[N], b[N], l[N], r[N];

int main()
{
    int n, q, k = 0;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
    {
        cin >> l[i] >> r[i];
        if (!l[i])
            k = i;
    }
    for (int i = 1; i <= n; ++i)
    {
        a[i] = i;
        cin >> b[i];
    }
    for (int i = 1; i < k; ++i)
        swap(a[l[i]], a[r[i]]);
    for (int i = q; i > k; --i)
        swap(b[l[i]], b[r[i]]);
    vector<int> v;
    for (int i = 1; i <= n; ++i)
        if (a[i] != b[i])
            v.push_back(i);
    if (v.size() == 2)
    {
        swap(a[v[0]], a[v[1]]);
        if (equal(a + 1, a + n + 1, b + 1))
        {
            cout << v[0] << ' ' << v[1];
            return 0;
        }
    }
    cout << -1;
}
