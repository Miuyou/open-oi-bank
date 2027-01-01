#include <bits/stdc++.h>
using namespace std;
int a[524300], ans;
bool ok = 1;
struct node
{
    int l, r;
};
node work(int l, int r)
{
    if (l == r)
        return {a[l], a[l]};
    int mid = (l + r) / 2;
    node x = work(l, mid), y = work(mid + 1, r);
    if (x.l > y.r)
    {
        ans++;
        swap(x, y);
    }
    if (x.r > y.l)
        ok = 0;
    return {x.l, y.r};
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    work(1, n);
    if (ok)
        cout << ans;
    else
        cout << -1;
}
