#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], w[N], ans[N];
bool better(int x, int y)
{
    if (w[x] != w[y])
        return w[x] > w[y];
    return x < y;
}
void down(int i, int m)
{
    while (2 * i <= m)
    {
        int j = 2 * i;
        if (j < m && better(a[j + 1], a[j]))
            j++;
        if (!better(a[j], a[i]))
            return;
        swap(a[i], a[j]);
        i = j;
    }
}
int main()
{
    int n, t;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &w[i]);
        a[i] = i;
    }
    for (int i = n / 2; i >= 1; --i)
        down(i, n);
    for (int i = 1; i <= t; ++i)
    {
        ans[i] = a[1];
        a[1] = a[n - i + 1];
        down(1, n - i);
    }
    for (int i = 1; i <= n - t; ++i)
        ans[t + i] = a[i];
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i == n ? '\n' : ' ');
}
