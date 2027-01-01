#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], p[N], cnt[N];
void change(int x, int y)
{
    ++cnt[p[x]];
    ++cnt[p[y]];
    swap(p[x], p[y]);
}
void down(int x, int m)
{
    while (x * 2 <= m)
    {
        int y = x * 2;
        if (y < m && a[p[y + 1]] > a[p[y]])
            ++y;
        if (a[p[y]] <= a[p[x]])
            break;
        change(x, y);
        x = y;
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[i] = i;
    }
    for (int i = n / 2; i; --i)
        down(i, n);
    for (int m = n; m > 1; --m)
    {
        change(1, m);
        down(1, m - 1);
    }
    for (int i = 1; i <= n; ++i)
        cout << p[i] << (i == n ? '\n' : ' ');
    for (int i = 1; i <= n; ++i)
        cout << cnt[i] << (i == n ? '\n' : ' ');
}
