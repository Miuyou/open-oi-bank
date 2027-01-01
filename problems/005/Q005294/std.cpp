#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
struct point
{
    int x[2];
} a[N];
int L[N][2], R[N][2], d, ls[N], rs[N];
bool cmp(point x, point y)
{
    return x.x[d] < y.x[d];
}
int build(int l, int r, int k)
{
    if (l > r)
        return 0;
    int p = (l + r) / 2;
    d = k;
    nth_element(a + l, a + p, a + r + 1, cmp);
    for (int i = 0; i < 2; ++i)
        L[p][i] = R[p][i] = a[p].x[i];
    ls[p] = build(l, p - 1, k ^ 1);
    rs[p] = build(p + 1, r, k ^ 1);
    for (int y : {ls[p], rs[p]})
        if (y)
            for (int i = 0; i < 2; ++i)
            {
                L[p][i] = min(L[p][i], L[y][i]);
                R[p][i] = max(R[p][i], R[y][i]);
            }
    return p;
}

int x[2], k;
priority_queue<long long> h;
long long sq(long long z)
{
    return z * z;
}
long long bound(int p)
{
    long long z = 0;
    for (int i = 0; i < 2; ++i)
        z += sq(max({L[p][i] - x[i], x[i] - R[p][i], 0}));
    return z;
}
void query(int p)
{
    long long z = sq(a[p].x[0] - x[0]) + sq(a[p].x[1] - x[1]);
    if ((int)h.size() < k || z < h.top())
    {
        h.push(z);
        if ((int)h.size() > k)
            h.pop();
    }
    int u = ls[p], v = rs[p];
    if (bound(u) > bound(v))
        swap(u, v);
    if (u && ((int)h.size() < k || bound(u) < h.top()))
        query(u);
    if (v && ((int)h.size() < k || bound(v) < h.top()))
        query(v);
}

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].x[0] >> a[i].x[1];
    int rt = build(1, n, 0);
    while (q--)
    {
        cin >> x[0] >> x[1] >> k;
        query(rt);
        long long z = 0;
        while (!h.empty())
        {
            z += h.top();
            h.pop();
        }
        cout << z << '\n';
    }
}
