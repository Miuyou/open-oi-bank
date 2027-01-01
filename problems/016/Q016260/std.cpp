#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
struct item
{
    int l, r, id;
    bool operator<(const item &b) const
    {
        return l < b.l;
    }
} b[N];
int main()
{
    int n, k, m = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> a[i] >> l >> r;
        r -= k - 1;
        if (l <= r)
            b[++m] = {l, r, i};
    }
    sort(b + 1, b + m + 1);
    int i = 1;
    while (i <= m)
    {
        int j = i + 1, r = b[i].r;
        while (j <= m && b[j].l <= r)
        {
            r = max(r, b[j].r);
            ++j;
        }
        vector<int> id, v;
        for (int h = i; h < j; ++h)
        {
            id.push_back(b[h].id);
            v.push_back(a[b[h].id]);
        }
        sort(id.begin(), id.end());
        sort(v.begin(), v.end());
        for (int h = 0; h < j - i; ++h)
            a[id[h]] = v[h];
        i = j;
    }
    for (int j = 1; j <= n; ++j)
        cout << a[j] << (j == n ? '\n' : ' ');
}
