#include <bits/stdc++.h>
using namespace std;
int a[5010], b[5010], sum, mx;
void work(int l, int r, int dep)
{
    if (l >= r)
        return;
    sum += r - l + 1;
    mx = max(mx, dep);
    int x = a[l], p = l;
    for (int i = l; i <= r; ++i)
        if (a[i] < x)
            b[p++] = a[i];
    int q = p;
    for (int i = l; i <= r; ++i)
        if (a[i] == x)
            b[q++] = a[i];
    int t = q;
    for (int i = l; i <= r; ++i)
        if (a[i] > x)
            b[t++] = a[i];
    copy(b + l, b + r + 1, a + l);
    work(l, p - 1, dep + 1);
    work(q, r, dep + 1);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    work(1, n, 1);
    cout << sum << " " << mx;
}
