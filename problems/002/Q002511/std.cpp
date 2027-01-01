#include <bits/stdc++.h>
using namespace std;
int a[300010], cnt;
void down(int x, int n)
{
    while (x * 2 <= n)
    {
        int y = x * 2;
        if (y < n && a[y + 1] > a[y])
            y++;
        if (a[x] >= a[y])
            break;
        swap(a[x], a[y]);
        cnt++;
        x = y;
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = n / 2; i >= 1; --i)
        down(i, n);
    cout << cnt << " ";
    cnt = 0;
    for (int i = n; i > 1; --i)
    {
        swap(a[1], a[i]);
        cnt++;
        down(1, i - 1);
    }
    cout << cnt;
}
