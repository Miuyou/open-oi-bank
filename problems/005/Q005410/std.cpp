#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

struct item
{
    int x, id;
} a[N];
int ans[N];
bool cmp(item x, item y)
{
    return x.x < y.x;
}
void build(int l, int r, int d)
{
    if (l > r)
        return;
    int m = (l + r) / 2;
    ans[a[m].id] = d;
    build(l, m - 1, d + 1);
    build(m + 1, r, d + 1);
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].x;
        a[i].id = i;
    }
    sort(a + 1, a + n + 1, cmp);
    build(1, n, 1);
    for (int i = 1; i <= n; ++i)
        printf("%d ", ans[i]);
}
