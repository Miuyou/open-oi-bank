#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], ans;
bool check(int x, int a, int b)
{
    if (!x)
        return true;
    if (x < a || x > b)
        return false;
    if (l[x] > x || (r[x] && r[x] < x))
    {
        swap(l[x], r[x]);
        ans++;
    }
    return check(l[x], a, x - 1) && check(r[x], x + 1, b);
}
int main()
{
    int n, s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &l[i], &r[i]);
    if (check(s, 1, n))
        cout << ans;
    else
        cout << -1;
}
