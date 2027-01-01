#include <bits/stdc++.h>
using namespace std;
int a[1000010], p[1000010], cnt, mx;
long long sum;
void solve(int l, int r, int d)
{
    cnt++;
    mx = max(mx, d);
    if (p[l] >= r)
    {
        sum += r - l;
        return;
    }
    sum += p[l] - l + 1;
    int mid = (l + r) / 2;
    solve(l, mid, d + 1);
    solve(mid + 1, r, d + 1);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    p[n] = n;
    for (int i = n - 1; i >= 1; --i)
        p[i] = a[i] > a[i + 1] ? i : p[i + 1];
    solve(1, n, 1);
    cout << cnt << " " << sum << " " << mx;
}
