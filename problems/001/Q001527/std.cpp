#include <bits/stdc++.h>
using namespace std;
struct node
{
    int x, id;
} a[500010];
bool cmp(node x, node y)
{
    if (x.x != y.x)
        return x.x < y.x;
    return x.id < y.id;
}
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i].x);
        a[i].id = i;
    }
    sort(a + 1, a + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
        ans = max(ans, a[i].id - i);
    cout << ans;
}
