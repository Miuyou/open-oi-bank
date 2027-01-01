#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
struct point
{
    int x[2], w;
} a[N];
int L[N][2], R[N][2], d, l[2], r[2];
long long s[N];
bool cmp(point x, point y)
{
    return x.x[d] < y.x[d];
}
int build(int x, int y, int k)
{
    int m = (x + y) / 2;
    d = k;
    nth_element(a + x, a + m, a + y + 1, cmp);
    s[m] = a[m].w;
    for (int i = 0; i < 2; ++i)
        L[m][i] = R[m][i] = a[m].x[i];
    int u = x < m ? build(x, m - 1, k ^ 1) : 0;
    int v = m < y ? build(m + 1, y, k ^ 1) : 0;
    for (int p : {u, v})
        if (p)
        {
            s[m] += s[p];
            for (int i = 0; i < 2; ++i)
            {
                L[m][i] = min(L[m][i], L[p][i]);
                R[m][i] = max(R[m][i], R[p][i]);
            }
        }
    return m;
}
long long query(int x, int y)
{
    if (x > y)
        return 0;
    int m = (x + y) / 2;
    bool all = 1, in = 1;
    for (int i = 0; i < 2; ++i)
    {
        if (L[m][i] > r[i] || R[m][i] < l[i])
            return 0;
        if (L[m][i] < l[i] || R[m][i] > r[i])
            all = 0;
        if (a[m].x[i] < l[i] || a[m].x[i] > r[i])
            in = 0;
    }
    if (all)
        return s[m];
    return query(x, m - 1) + query(m + 1, y) + (in ? a[m].w : 0);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].x[0] >> a[i].x[1] >> a[i].w;
    build(1, n, 0);
    while (q--)
    {
        cin >> l[0] >> r[0] >> l[1] >> r[1];
        cout << query(1, n) << '\n';
    }
}
