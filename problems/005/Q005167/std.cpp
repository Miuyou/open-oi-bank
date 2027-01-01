#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N], h[N], pos[N], n;
bool lessx(int i, int j)
{
    int x = h[i], y = h[j];
    return a[x] == a[y] ? x < y : a[x] < a[y];
}
void change(int i, int j)
{
    swap(pos[h[i]], pos[h[j]]);
    swap(h[i], h[j]);
}
void down(int i)
{
    while (i * 2 <= n)
    {
        int j = i * 2;
        if (j < n && lessx(j + 1, j))
            ++j;
        if (!lessx(j, i))
            break;
        change(i, j);
        i = j;
    }
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        h[i] = pos[i] = i;
    }
    for (int i = n / 2; i; --i)
        down(i);
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        int j = pos[x];
        a[x] = y;
        while (j > 1 && lessx(j, j / 2))
        {
            change(j, j / 2);
            j /= 2;
        }
        down(j);
        printf("%d\n", h[1]);
    }
}
