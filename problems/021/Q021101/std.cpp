#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], c[N], m, ans;
int edge(int i)
{
    return i >= 2 && i <= m && c[i] != c[i / 2];
}
void change(int x, int y)
{
    int p[] = {x, y, x * 2, x * 2 + 1, y * 2, y * 2 + 1};
    sort(p, p + 6);
    int k = unique(p, p + 6) - p;
    for (int i = 0; i < k; ++i)
        ans -= edge(p[i]);
    swap(a[x], a[y]);
    swap(c[x], c[y]);
    for (int i = 0; i < k; ++i)
        ans += edge(p[i]);
}
void down(int x, bool build)
{
    while (x * 2 <= m)
    {
        int y = x * 2;
        if (y < m && a[y + 1] > a[y])
            ++y;
        if (a[y] <= a[x])
            break;
        if (build)
        {
            swap(a[x], a[y]);
            swap(c[x], c[y]);
        }
        else
            change(x, y);
        x = y;
    }
}
int main()
{
    cin >> m;
    for (int i = 1; i <= m; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
        cin >> c[i];
    for (int i = m / 2; i >= 1; --i)
        down(i, true);
    ans = 1;
    for (int i = 2; i <= m; ++i)
        ans += edge(i);
    cout << ans;
    while (m > 1)
    {
        change(1, m);
        ans -= edge(m);
        --m;
        down(1, false);
        cout << " " << ans;
    }
    cout << "\n";
}
